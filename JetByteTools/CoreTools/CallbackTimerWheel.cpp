///////////////////////////////////////////////////////////////////////////////
// File: CallbackTimerWheel.cpp
///////////////////////////////////////////////////////////////////////////////
//
// The code in this file is released under the The MIT License (MIT)
//
// Copyright (c) 2010 JetByte Limited.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
// THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
// DEALINGS IN THE SOFTWARE.
//
///////////////////////////////////////////////////////////////////////////////

#include "JetByteTools/Admin/Admin.h"

#include "CallbackTimerWheel.h"
#include "TickCountProvider.h"
#include "TickCountCompare.h"
#include "Exception.h"
#include "ExceptionLeakPrevention.h"
#include "ToString.h"
#include "NullCallbackTimerQueueMonitor.h"
#include "DebugTrace.h"
#include "CheckedMemset.h"

#if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_DUMP_ON_FAILURE == 1)
#include "CrashDumpGenerator.h"
#endif

#pragma hdrstop

#include <algorithm>          // for min

///////////////////////////////////////////////////////////////////////////////
// Using directives
///////////////////////////////////////////////////////////////////////////////

using std::min;

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {

///////////////////////////////////////////////////////////////////////////////
// Constants
///////////////////////////////////////////////////////////////////////////////

static constexpr Milliseconds s_defaultTimerGranularity = 15;

///////////////////////////////////////////////////////////////////////////////
// File level statics
///////////////////////////////////////////////////////////////////////////////

static const CTickCountProvider s_tickProvider;

static CNullCallbackTimerQueueMonitor s_monitor;

///////////////////////////////////////////////////////////////////////////////
// Static helper functions
///////////////////////////////////////////////////////////////////////////////

static size_t CalculateNumberOfTimers(
   Milliseconds maximumTimeout,
   Milliseconds timerGranularity);

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerWheel
///////////////////////////////////////////////////////////////////////////////

template <typename traits>
TCallbackTimerWheel<traits>::TCallbackTimerWheel(
   const Milliseconds maximumTimeout)
   :  TCallbackTimerWheel(s_monitor, maximumTimeout, s_defaultTimerGranularity, s_tickProvider)
{
}

template <typename traits>
TCallbackTimerWheel<traits>::TCallbackTimerWheel(
   IMonitorCallbackTimerQueue &monitor,
   const Milliseconds maximumTimeout)
   :  TCallbackTimerWheel(monitor, maximumTimeout, s_defaultTimerGranularity, s_tickProvider)
{
}

template <typename traits>
TCallbackTimerWheel<traits>::TCallbackTimerWheel(
   const Milliseconds maximumTimeout,
   const Milliseconds timerGranularity)
   :  TCallbackTimerWheel(s_monitor, maximumTimeout, timerGranularity, s_tickProvider)
{
}

template <typename traits>
TCallbackTimerWheel<traits>::TCallbackTimerWheel(
   IMonitorCallbackTimerQueue &monitor,
   const Milliseconds maximumTimeout,
   const Milliseconds timerGranularity)
   :  TCallbackTimerWheel(monitor, maximumTimeout, timerGranularity, s_tickProvider)
{
}

template <typename traits>
TCallbackTimerWheel<traits>::TCallbackTimerWheel(
   const Milliseconds maximumTimeout,
   const IProvideTickCount &tickCountProvider)
   :  TCallbackTimerWheel(s_monitor, maximumTimeout, s_defaultTimerGranularity, tickCountProvider)
{
}

template <typename traits>
TCallbackTimerWheel<traits>::TCallbackTimerWheel(
   IMonitorCallbackTimerQueue &monitor,
   const Milliseconds maximumTimeout,
   const IProvideTickCount &tickCountProvider)
   :  TCallbackTimerWheel(monitor, maximumTimeout, s_defaultTimerGranularity, tickCountProvider)
{
}

template <typename traits>
TCallbackTimerWheel<traits>::TCallbackTimerWheel(
   const Milliseconds maximumTimeout,
   const Milliseconds timerGranularity,
   const IProvideTickCount &tickCountProvider)
   :  TCallbackTimerWheel(s_monitor, maximumTimeout, timerGranularity, tickCountProvider)
{
}

template <typename traits>
TCallbackTimerWheel<traits>::TCallbackTimerWheel(
   IMonitorCallbackTimerQueue &monitor,
   const Milliseconds maximumTimeout,
   const Milliseconds timerGranularity,
   const IProvideTickCount &tickCountProvider)
   :  m_monitor(monitor),
      m_maximumTimeout(maximumTimeout),
      m_timerGranularity(timerGranularity),
      m_numTimers(CalculateNumberOfTimers(m_maximumTimeout, m_timerGranularity)),
      m_tickCountProvider(tickCountProvider),
      m_currentTime(m_tickCountProvider.GetTickCount()),
      m_pTimersStart(CreateTimerWheel(m_numTimers)),
      m_pTimersEnd(m_pTimersStart + m_numTimers),
      m_pNow(m_pTimersStart),
      m_pFirstTimerSetHint(nullptr),
      m_numTimersSet(0),
      m_pTimeoutsToBeHandled(nullptr),
      m_pTimeoutsThatHaveBeenHandled(nullptr),
      m_shuttingDown(false)
{
}

template <typename traits>
TCallbackTimerWheel<traits>::~TCallbackTimerWheel()
{
   JETBYTE_CATCH_AND_LOG_ALL_IN_DESTRUCTORS_IF_ENABLED_START

   WaitForShutdownToComplete();

   #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES == 1)
   // MUST use Erase as we delete the node and Fast/FastAndDirty both require the nodes
   // to continue to exist so that the iteration can continue.

   m_activeHandles.Clear(ActiveHandles::ClearFlags::Erase, [&](TimerData *pData) -> void {
      delete pData;

      if constexpr (traits::monitor)
      {
         m_monitor.OnTimerDeleted();
      }
   });
   #endif

   delete [] m_pTimersStart;

   JETBYTE_CATCH_AND_LOG_ALL_IN_DESTRUCTORS_IF_ENABLED_END
}

template <typename traits>
void TCallbackTimerWheel<traits>::BeginShutdown()
{
   BeginShutdown(*this);
}

template <typename traits>
bool TCallbackTimerWheel<traits>::WaitForShutdownToComplete(
   const Milliseconds timeout)
{
   return WaitForShutdownToComplete(*this, timeout);
}

template <typename traits>
void TCallbackTimerWheel<traits>::BeginShutdown(
   IHandleTimerQueueTimeouts &timeoutHandler)
{
   if (m_shuttingDown.ToggleIfFalse())
   {
      timeoutHandler.BeginTimeoutHandling();
   }
}

template <typename traits>
bool TCallbackTimerWheel<traits>::WaitForShutdownToComplete(
   IHandleTimerQueueTimeouts &timeoutHandler,
   const Milliseconds timeout)
{
   (void)timeout;

   BeginShutdown(timeoutHandler);

   HandleTimeouts();

   timeoutHandler.EndTimeoutHandling();

   return true;
}

template <typename traits>
Milliseconds TCallbackTimerWheel<traits>::GetNextTimeout()
{
   Milliseconds nextTimeout = INFINITE;

   // We need to work out the time difference between now and the first timer that is set.

   if (!m_pFirstTimerSetHint)
   {
      m_pFirstTimerSetHint = GetFirstTimerSet();
   }

   if (m_pFirstTimerSetHint)
   {
      // A timer is set! Calculate the timeout in ms

      nextTimeout = static_cast<Milliseconds>(((m_pFirstTimerSetHint >= m_pNow ? (m_pFirstTimerSetHint - m_pNow) : ((m_pTimersEnd - m_pNow) + m_pFirstTimerSetHint - m_pTimersStart)) + 1) * m_timerGranularity);

      const Milliseconds now = m_tickCountProvider.GetTickCount();

      if (now != m_currentTime)
      {
         // Time has moved on, adjust the next timeout to take into account the difference between now and
         // the timer wheel's view of the current time...

         const Milliseconds timeDiff = (now > m_currentTime ? now - m_currentTime : m_currentTime - now);

         if (timeDiff > nextTimeout)
         {
            nextTimeout = 0;
         }
         else
         {
            nextTimeout -= timeDiff;
         }
      }

      const Milliseconds maximumTimeoutAtTimerGranularity = ((m_maximumTimeout / m_timerGranularity) + 1) * m_timerGranularity;

      if (nextTimeout > maximumTimeoutAtTimerGranularity)
      {
         throw CException(
            _T("CCallbackTimerWheel::GetNextTimeout()"),
            _T("Next timeout: ") + ToString(nextTimeout) + _T(" is larger than max: ") + ToString(maximumTimeoutAtTimerGranularity));
      }
   }

   return nextTimeout;
}

template <typename traits>
TCallbackTimerWheel<traits>::TimerData **TCallbackTimerWheel<traits>::GetFirstTimerSet() const
{
   TimerData **pFirstTimer = nullptr;

   if (m_numTimersSet != 0)
   {
      // Scan forwards from now to the end of the array...

      for (TimerData **p = m_pNow; !pFirstTimer && p < m_pTimersEnd; ++p)
      {
         if (*p)
         {
            pFirstTimer = p;
         }
      }

      if (!pFirstTimer)
      {
         // We havent yet found our first timer, now scan from the start of the array to
         // now...

         for (TimerData **p = m_pTimersStart; !pFirstTimer && p < m_pNow; ++p)
         {
            if (*p)
            {
               pFirstTimer = p;
            }
         }
      }

      if (!pFirstTimer)
      {
         throw CException(_T("CCallbackTimerWheel::GetFirstTimerSet()"), _T("Unexpected, no timer set but count = ") + ToString(m_numTimersSet));
      }
   }

   return pFirstTimer;
}

template <typename traits>
bool TCallbackTimerWheel<traits>::BeginTimeoutHandling()
{
   bool newTimeouts = false;

   CLockableObject::Owner lock(m_lock);

   if (m_numTimersSet)
   {
      const auto now = m_tickCountProvider.GetTickCount() + (m_shuttingDown ? m_maximumTimeout : 0);

      #if (JETBYTE_PERF_TIMER_WHEEL_HANDLE_ALL_TIMERS_IN_BEGIN_TIMEOUT_HANDLING == 1)

      auto *pNewTimeouts = GetAllTimersToProcess(now);

      #else

      auto *pNewTimeouts = GetTimersToProcess(now);

      #endif

      if (pNewTimeouts)
      {
         newTimeouts = true;

         if (m_pTimeoutsToBeHandled)
         {
            m_pTimeoutsToBeHandled->AddToEnd(pNewTimeouts);
         }
         else
         {
            m_pTimeoutsToBeHandled = pNewTimeouts;
         }
      }
   }

   return newTimeouts;
}

template <typename traits>
size_t TCallbackTimerWheel<traits>::HandleTimeouts()
{
   TimerData *pTimersToHandle = nullptr;

   {
      CLockableObject::Owner lock(m_lock);

      std::swap(pTimersToHandle, m_pTimeoutsToBeHandled);
   }

   size_t timersHandled = 0;

   auto pTimers = pTimersToHandle;

   while (pTimers)
   {
      pTimers = pTimers->HandleTimeout(m_shuttingDown);

      if constexpr (traits::monitor)
      {
         m_monitor.OnTimer();
      }

      timersHandled++;
   }

   {
      CLockableObject::Owner lock(m_lock);

      if (m_pTimeoutsThatHaveBeenHandled)
      {
         m_pTimeoutsThatHaveBeenHandled->AddToEnd(pTimersToHandle);
      }
      else
      {
         m_pTimeoutsThatHaveBeenHandled = pTimersToHandle;
      }
   }

   return timersHandled;
}

template <typename traits>
void TCallbackTimerWheel<traits>::EndTimeoutHandling()
{
   CLockableObject::Owner lock(m_lock);

   TimerData *pTimers = m_pTimeoutsThatHaveBeenHandled;

   m_pTimeoutsThatHaveBeenHandled = nullptr;

   const TimerData *pDeadTimer = nullptr;

   while (pTimers)
   {
      if (pTimers->DeleteAfterTimeout())
      {
         pDeadTimer = pTimers;
      }

      pTimers = pTimers->TimeoutHandlingComplete();

      if (pDeadTimer)
      {
         #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES == 1)
         if (!m_activeHandles.Erase(pDeadTimer))
         {
            #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_NOISY_FAILURE == 1)
            OutputEx(_T("CCallbackTimerWheel::EndTimeoutHandling() - Invalid handle"));
            #endif

            #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_DUMP_ON_FAILURE == 1)
            CCrashDumpGenerator::GenerateDumpHere(_T("TimerWheelDeleteInvalidHandle"), CCrashDumpGenerator::PerDumpTypeMaxDumpLimits);
            #endif

            throw CException(
               _T("CCallbackTimerWheel::EndTimeoutHandling()"),
               _T("Invalid handle"));
         }
         #endif

         delete pDeadTimer;

         if constexpr (traits::monitor)
         {
            m_monitor.OnTimerDeleted();
         }

         pDeadTimer = nullptr;
      }
   }
}

template <typename traits>
IQueueTimers::Handle TCallbackTimerWheel<traits>::CreateTimer()
{
#pragma warning(suppress: 28197) // Possibly leaking memory. No, we're not.
   const auto *pData = new TimerData();

   return OnTimerCreated(pData);
}

template <typename traits>
TCallbackTimerWheel<traits>::Handle TCallbackTimerWheel<traits>::OnTimerCreated(
   const TimerData *pData)
{
   #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES == 1)
   if (!m_activeHandles.Insert(pData).second)
   {
      const _tstring errorMessage = _T("Timer handle: ") + ToString(reinterpret_cast<Handle>(pData)) + _T(" is already in the handle map");

      #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_NOISY_FAILURE == 1)
      OutputEx(_T("CCallbackTimerWheel::OnTimerCreated() - ") + errorMessage);
      #endif

      #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_DUMP_ON_FAILURE == 1)
      CCrashDumpGenerator::GenerateDumpHere(_T("TimerWheelDuplicateHandleInsert"), CCrashDumpGenerator::PerDumpTypeMaxDumpLimits);
      #endif

      throw CException(
         _T("CCallbackTimerWheel::OnTimerCreated()"),
         errorMessage);
   }
   #endif

   if constexpr (traits::monitor)
   {
      m_monitor.OnTimerCreated();
   }

   return reinterpret_cast<Handle>(pData);
}

template <typename traits>
Milliseconds TCallbackTimerWheel<traits>::CalculateTimeout(
   const Milliseconds timeout)
{
   const Milliseconds now = m_tickCountProvider.GetTickCount();

   if (m_numTimersSet == 0)
   {
      m_currentTime = now;

      m_pNow = m_pTimersStart;
   }

   const Milliseconds actualTimeout = timeout + (now - m_currentTime);

   if (actualTimeout > m_maximumTimeout)
   {
      throw CException(
         _T("CCallbackTimerWheel::CalculateTimeout()"),
         _T("Timeout is too long. Max is: ") + ToString(m_maximumTimeout) +
         _T(" tried to set: ") + ToString(actualTimeout) +
         _T(" (") + ToString(timeout) +
         _T(") - now = ") + ToString(now) +
         _T(" m_currentTime = ") + ToString(m_currentTime));
   }

   return actualTimeout;
}

template <typename traits>
bool TCallbackTimerWheel<traits>::TimerIsSet(
   const Handle &handle) const
{
   if (handle != IQueueTimers::InvalidHandleValue)
   {
      const TimerData &data = ValidateHandle(handle);

      return data.TimerIsSet();
   }

   return false;
}

template <typename traits>
bool TCallbackTimerWheel<traits>::SetTimer(
   const Handle &handle,
   Timer &timer,
   const Milliseconds timeout,
   const UserData userData,
   const SetTimerIf setTimerIf,
   bool *pOptionalFirstToExpireHasChanged)
{
   if (m_shuttingDown)
   {
      throw CException(
         _T("CCallbackTimerWheel::SetTimer()"),
         _T("Too late, shutting down"));
   }

   TimerData &data = ValidateHandle(handle);

   const bool wasPending = data.TimerIsSet();

   if (setTimerIf == SetTimerAlways || !wasPending)
   {
      const Milliseconds actualTimeout = CalculateTimeout(timeout);

      size_t previousOffset = 0;
   
      if (wasPending)
      {
         if (pOptionalFirstToExpireHasChanged)
         {
            previousOffset = data.GetAbsoluteTimeout() / m_timerGranularity;
         }

         data.CancelTimer();
      }

      data.UpdateData(timer, userData);

      InsertTimer(actualTimeout, data, wasPending, previousOffset, pOptionalFirstToExpireHasChanged);

      if constexpr (traits::monitor)
      {
         m_monitor.OnTimerSet(wasPending);
      }
   }
   else if (pOptionalFirstToExpireHasChanged)
   {
      *pOptionalFirstToExpireHasChanged = false;
   }

   return wasPending;
}

template <typename traits>
void TCallbackTimerWheel<traits>::SetTimer(
   Timer &timer,
   const Milliseconds timeout,
   const UserData userData,
   bool *pOptionalFirstToExpireHasChanged)
{
   if (m_shuttingDown)
   {
      throw CException(
         _T("CCallbackTimerWheel::SetTimer()"),
         _T("Too late, shutting down"));
   }

   const Milliseconds actualTimeout = CalculateTimeout(timeout);

   #pragma warning(suppress: 28197) // Possibly leaking memory. No, we're not.
   auto *pData = new TimerData(actualTimeout, timer, userData);

   OnTimerCreated(pData);

   InsertTimer(actualTimeout, *pData, false, 0, pOptionalFirstToExpireHasChanged);

   if constexpr (traits::monitor)
   {
      m_monitor.OnOneOffTimerSet();
   }
}

template <typename traits>
bool TCallbackTimerWheel<traits>::UpdateTimer(
   const Handle &handle,
   Timer &timer,
   const Milliseconds timeout,
   const UserData userData,
   const UpdateTimerIf updateIf,
   bool *pWasUpdated,
   bool *pOptionalFirstToExpireHasChanged)
{
   if (m_shuttingDown)
   {
      throw CException(
         _T("CCallbackTimerWheel::UpdateTimer()"),
         _T("Too late, shutting down"));
   }

   bool updated = false;

   TimerData &data = ValidateHandle(handle);

   const bool wasPending = data.TimerIsSet();

   if (wasPending)
   {
      if (updateIf == UpdateAlwaysNoTimeoutChange)
      {
         updated = true;

         data.UpdateData(timer, userData);
      }
      else
      {
         const Milliseconds currentTimeout = data.GetAbsoluteTimeout();

         const Milliseconds actualTimeout = CalculateTimeout(timeout);

         if (updateIf == UpdateAlways ||
            (updateIf == UpdateTimerIfNewTimeIsLater && actualTimeout > currentTimeout) ||
            (updateIf == UpdateTimerIfNewTimeIsSooner && actualTimeout < currentTimeout))
         {
            updated = true;

            const size_t previousOffset = data.GetAbsoluteTimeout() / m_timerGranularity;

            data.CancelTimer();

            data.UpdateData(timer, userData);

            InsertTimer(actualTimeout, data, wasPending, previousOffset, pOptionalFirstToExpireHasChanged);
         }
      }
   }
   else
   {
      const Milliseconds actualTimeout = CalculateTimeout(timeout);

      data.UpdateData(timer, userData);

      InsertTimer(actualTimeout, data, false, 0, pOptionalFirstToExpireHasChanged);

      updated = true;
   }

   if constexpr (traits::monitor)
   {
      m_monitor.OnTimerUpdated(wasPending, updated);
   }

   if (pWasUpdated)
   {
      *pWasUpdated = updated;
   }

   return wasPending;
}

template <typename traits>
void TCallbackTimerWheel<traits>::InsertTimer(
   const Milliseconds timeout,
   TimerData &data,
   const bool wasPending,
   const size_t previousOffset,
   bool *pOptionalFirstToExpireHasChanged)
{
   const size_t timerOffset = timeout / m_timerGranularity;

   TimerData **ppTimer = GetTimerAtOffset(timerOffset);

   const bool timerWasSetAtThisOffset = pOptionalFirstToExpireHasChanged ? (wasPending && (previousOffset == timerOffset)) || (*ppTimer != nullptr) : false;

   data.SetTimer(timeout, ppTimer, *ppTimer);

   if (!wasPending)
   {
      if (0 == ++m_numTimersSet)
      {
         // number of timers set counter has wrapped!

         throw CException(_T("CCallbackTimerWheel::InsertTimer()"), _T("Too many timers set!"));
      }
   }

   m_pFirstTimerSetHint = nullptr;

   if (pOptionalFirstToExpireHasChanged)
   {
      m_pFirstTimerSetHint = GetFirstTimerSet();

      *pOptionalFirstToExpireHasChanged = (m_pFirstTimerSetHint == ppTimer) && !timerWasSetAtThisOffset;
   }
}

template <typename traits>
bool TCallbackTimerWheel<traits>::CancelTimer(
   const Handle &handle,
   bool *pOptionalFirstToExpireHasChanged)
{
   if (m_shuttingDown)
   {
      throw CException(
         _T("CCallbackTimerWheel::CancelTimer()"),
         _T("Too late, shutting down"));
   }

   TimerData &data = ValidateHandle(handle);

   bool wasSetAtThisOffset = false;

   TimerData **pPreviouslyFirstSetTimer = nullptr;

   if (pOptionalFirstToExpireHasChanged)
   {
      const size_t ourOffset = data.GetAbsoluteTimeout() / m_timerGranularity;

      pPreviouslyFirstSetTimer = m_pFirstTimerSetHint ? m_pFirstTimerSetHint : GetFirstTimerSet();

      if (pPreviouslyFirstSetTimer)
      {
         const size_t firstSetOffset = ((*pPreviouslyFirstSetTimer)->GetAbsoluteTimeout() / m_timerGranularity);

         wasSetAtThisOffset = (ourOffset == firstSetOffset);
      }
   }

   const bool wasPending = data.CancelTimer();

   if (wasPending)
   {
      OnTimerCancelled();
   }

   if (m_numTimersSet != 0)
   {
      if (pOptionalFirstToExpireHasChanged)
      {
         // this may cost too much

         m_pFirstTimerSetHint = GetFirstTimerSet();
      }
   }

   if (pOptionalFirstToExpireHasChanged)
   {
      *pOptionalFirstToExpireHasChanged = wasPending && wasSetAtThisOffset && (m_pFirstTimerSetHint != pPreviouslyFirstSetTimer);
   }

   if constexpr (traits::monitor)
   {
      m_monitor.OnTimerCancelled(wasPending);
   }

   return wasPending;
}

template <typename traits>
void TCallbackTimerWheel<traits>::OnTimerCancelled()
{
   --m_numTimersSet;

   m_pFirstTimerSetHint = nullptr;
}

template <typename traits>
bool TCallbackTimerWheel<traits>::DestroyTimer(
   Handle &handle,
   bool *pOptionalFirstToExpireHasChanged)
{
   TimerData &data = ValidateHandle(handle);

   const TimerData * const *pPreviouslyFirstSetTimer = m_pFirstTimerSetHint;

   bool wasSetAtThisOffset = false;

   if (pOptionalFirstToExpireHasChanged)
   {
      const size_t ourOffset = data.GetAbsoluteTimeout() / m_timerGranularity;

      if (m_pFirstTimerSetHint)
      {
         const size_t firstSetOffset = ((*m_pFirstTimerSetHint)->GetAbsoluteTimeout() / m_timerGranularity);

         wasSetAtThisOffset = (ourOffset == firstSetOffset);
      }
   }

   const bool wasPending = data.CancelTimer();

   if (pOptionalFirstToExpireHasChanged)
   {
      *pOptionalFirstToExpireHasChanged = wasPending && wasSetAtThisOffset && (m_pFirstTimerSetHint != pPreviouslyFirstSetTimer);
   }

   handle = InvalidHandleValue;

   if constexpr (traits::monitor)
   {
      m_monitor.OnTimerDestroyed(wasPending);
   }

   if (data.HasTimedOut())
   {
      data.SetDeleteAfterTimeout();
   }
   else
   {
      #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES == 1)
      if (!m_activeHandles.Erase(&data))
      {
         #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_NOISY_FAILURE == 1)
         OutputEx(_T("CCallbackTimerWheel::DestroyTimer()- Invalid handle"));
         #endif

         #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_DUMP_ON_FAILURE == 1)
         CCrashDumpGenerator::GenerateDumpHere(_T("TimerWheelDeleteInvalidHandle"), CCrashDumpGenerator::PerDumpTypeMaxDumpLimits);
         #endif
      }
      #endif

      delete &data;

      if constexpr (traits::monitor)
      {
         m_monitor.OnTimerDeleted();
      }
   }

   if (wasPending)
   {
      OnTimerCancelled();
   }

   return wasPending;
}

template <typename traits>
Milliseconds TCallbackTimerWheel<traits>::GetMaximumTimeout() const
{
   return m_maximumTimeout;
}

template <typename traits>
TCallbackTimerWheel<traits>::TimerData &TCallbackTimerWheel<traits>::ValidateHandle(
   const Handle &handle) const
{
   if (!handle)
   {
      throw CException(
         _T("CCallbackTimerWheel::ValidateHandle()"),
         _T("Invalid timer handle: handle is null"));
   }

   auto *pData = reinterpret_cast<TimerData *>(handle);

   #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES == 1)
   const ActiveHandles::Iterator it = m_activeHandles.Find(pData);

   if (it == m_activeHandles.End())
   {
      // The following warning is generated when /Wp64 is set in a 32bit build. At present I think
      // it's due to some confusion, and even if it isn't then it's not that crucial...
      #pragma warning(push, 4)
      #pragma warning(disable: 4244)
      const _tstring errorMessage = _T("Invalid timer handle: ") + ToString(handle);
      #pragma warning(pop)

      #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_NOISY_FAILURE == 1)
      OutputEx(_T("CCallbackTimerWheel::ValidateHandle() - ") + errorMessage);
      #endif

      #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_DUMP_ON_FAILURE == 1)
      CCrashDumpGenerator::GenerateDumpHere(_T("TimerWheelInvalidHandle"), CCrashDumpGenerator::PerDumpTypeMaxDumpLimits);
      #endif

      throw CException(
         _T("CCallbackTimerWheel::ValidateHandle()"),
         errorMessage);
   }
   #endif

   if (pData->DeleteAfterTimeout())
   {
      // The following warning is generated when /Wp64 is set in a 32bit build. At present I think
      // it's due to some confusion, and even if it isn't then it's not that crucial...
      #pragma warning(push, 4)
      #pragma warning(disable: 4244)
      throw CException(
         _T("CCallbackTimerWheel::ValidateHandle()"),
         _T("Invalid timer handle: ") + ToString(handle));
      #pragma warning(pop)
   }

   return *pData;
}

template <typename traits>
TCallbackTimerWheel<traits>::TimerData *TCallbackTimerWheel<traits>::GetAllTimersToProcess(
   const Milliseconds now)
{
   TimerData *pTimers = nullptr;

   TimerData *pLastTimer = nullptr;

   // Round 'now' down to the timer granularity of the wheel...

   // The wheel steps in granularity sized steps from the initial m_currentTime that is set
   // when the wheel is created. The tick provider may be providing ticks at a different
   // granularity and it's important that we only ever step the current time of the wheel
   // forward in wheel granularity sized steps, otherwise the timeouts in the wheel will
   // change.

   const DWORD difference = CTickCountCompare::Difference(m_currentTime, now);

   const DWORD differenceInGranularity = (difference / m_timerGranularity) * m_timerGranularity;

   const Milliseconds thisTime = m_currentTime + differenceInGranularity;

   while (m_numTimersSet && m_currentTime != thisTime)
   {
      TimerData **ppTimers = GetTimerAtOffset(0);

      TimerData *pTheseTimers = *ppTimers;

      if (pTheseTimers)
      {
         pTheseTimers->Unlink();

         if (!pTimers)
         {
            pTimers = pTheseTimers;
         }

         if (pLastTimer)
         {
            pLastTimer->AddTimedOutTimers(pTheseTimers);
         }

         pLastTimer = PrepareTimersForHandleTimeout(pTheseTimers);
      }

      // Step along the wheel...

      m_pNow++;

      if (m_pNow >= m_pTimersEnd)
      {
         m_pNow = m_pTimersStart + (m_pNow - m_pTimersEnd);
      }

      m_currentTime += m_timerGranularity;
   }

   m_currentTime = thisTime;

   if (pTimers)
   {
      m_pFirstTimerSetHint = nullptr;
   }

   return pTimers;
}

template <typename traits>
TCallbackTimerWheel<traits>::TimerData *TCallbackTimerWheel<traits>::PrepareTimersForHandleTimeout(
   TimerData *pTimers)
{
   TimerData *pLastTimer = pTimers;

   while (pTimers)
   {
      pLastTimer = pTimers;

      pTimers = pTimers->PrepareForHandleTimeout();

      m_numTimersSet--;
   }

   return pLastTimer;
}

template <typename traits>
TCallbackTimerWheel<traits>::TimerData *TCallbackTimerWheel<traits>::GetTimersToProcess(
   const Milliseconds now)
{
   TimerData *pTimers = nullptr;

   // Round 'now' down to the timer granularity of the wheel...

   // The wheel steps in granularity sized steps from the initial m_currentTime that is set
   // when the wheel is created. The tick provider may be providing ticks at a different
   // granularity and it's important that we only ever step the current time of the wheel
   // forward in wheel granularity sized steps, otherwise the timeouts in the wheel will
   // change.

   const DWORD difference = CTickCountCompare::Difference(m_currentTime, now);

   const DWORD differenceInGranularity = (difference / m_timerGranularity) * m_timerGranularity;

   const Milliseconds thisTime = m_currentTime + differenceInGranularity;

   while (!pTimers && m_currentTime != thisTime)
   {
      TimerData **ppTimers = GetTimerAtOffset(0);

      pTimers = *ppTimers;

      if (pTimers)
      {
         pTimers->Unlink();
      }

      // Step along the wheel...

      m_pNow++;

      if (m_pNow >= m_pTimersEnd)
      {
         m_pNow = m_pTimersStart + (m_pNow - m_pTimersEnd);
      }

      m_currentTime += m_timerGranularity;
   }

   if (pTimers)
   {
      m_pFirstTimerSetHint = nullptr;
   }

   return pTimers;
}

template <typename traits>
TCallbackTimerWheel<traits>::TimerData **TCallbackTimerWheel<traits>::GetTimerAtOffset(
   const size_t offset) const
{
   TimerData **pNext = m_pNow + offset;

   if (pNext >= m_pTimersEnd)
   {
      pNext = m_pTimersStart + (pNext - m_pTimersEnd);
   }

   return pNext;
}

template <typename traits>
TCallbackTimerWheel<traits>::TimerData **TCallbackTimerWheel<traits>::CreateTimerWheel(
   const size_t numTimers)
{
   auto **ppTimers = new TimerData*[numTimers];

   CheckedByteSet(ppTimers, sizeof(TimerData*) * numTimers, 0);

   return ppTimers;
}

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerWheelTimerData
///////////////////////////////////////////////////////////////////////////////

TCallbackTimerWheelTimerData::TCallbackTimerWheelTimerData()
   :  m_ppPrevious(nullptr),
      m_pNext(nullptr),
      m_pNextTimedout(nullptr),
      m_processingTimeout(false),
      m_deleteAfterTimeout(false)
{
}

TCallbackTimerWheelTimerData::TCallbackTimerWheelTimerData(
   const Milliseconds absoluteTimeout,
   IQueueTimers::Timer &timer,
   const IQueueTimers::UserData userData)
   :  m_ppPrevious(nullptr),
      m_pNext(nullptr),
      m_pNextTimedout(nullptr),
      m_active(absoluteTimeout, timer, userData),
      m_processingTimeout(false),
      m_deleteAfterTimeout(true)
{
}

bool TCallbackTimerWheelTimerData::DeleteAfterTimeout() const
{
   return m_deleteAfterTimeout;
}

bool TCallbackTimerWheelTimerData::TimerIsSet() const
{
   return m_ppPrevious != nullptr;
}

Milliseconds TCallbackTimerWheelTimerData::GetAbsoluteTimeout() const
{
   // We could do it without extra data per timer, by working out where we are in the
   // wheel, we would have to walk back along the list of timers set for this time
   // until we get to the front and then work out where the front was in relation to
   // m_pNow and then use the granularity...

   return m_active.absoluteTimeout;
}

bool TCallbackTimerWheelTimerData::CancelTimer()
{
   bool timerWasSet = false;

   if (m_ppPrevious)
   {
      if (m_pNext)
      {
         m_pNext->m_ppPrevious = m_ppPrevious;
      }

      *m_ppPrevious = m_pNext;

      m_ppPrevious = nullptr;
      m_pNext = nullptr;

      m_active.Clear();

      timerWasSet = true;
   }

   return timerWasSet;
}

bool TCallbackTimerWheelTimerData::HasTimedOut() const
{
   return m_processingTimeout;
}

void TCallbackTimerWheelTimerData::SetDeleteAfterTimeout()
{
   m_deleteAfterTimeout = true;
}

void TCallbackTimerWheelTimerData::UpdateData(
   IQueueTimers::Timer &timer,
   const IQueueTimers::UserData userData)
{
   if (m_deleteAfterTimeout)
   {
      throw CException(
         _T("TCallbackTimerWheelTimerData::UpdateData()"),
         _T("Internal Error: Can't update one shot timers or timers pending deletion"));
   }

   m_active.pTimer = &timer;

   m_active.userData = userData;
}

void TCallbackTimerWheelTimerData::SetTimer(
   const Milliseconds timeout,
   TCallbackTimerWheelTimerData **ppPrevious,
   TCallbackTimerWheelTimerData *pNext)
{
   if (m_ppPrevious)
   {
      throw CException(
         _T("TCallbackTimerWheelTimerData::SetTimer()"),
         _T("Internal Error: Timer is already set"));
   }

   m_active.absoluteTimeout = timeout;

   m_ppPrevious = ppPrevious;

   m_pNext = pNext;

   if (m_pNext)
   {
      m_pNext->m_ppPrevious = &m_pNext;
   }

   *ppPrevious = this;
}

TCallbackTimerWheelTimerData *TCallbackTimerWheelTimerData::OnTimer(
   const bool shuttingDownWhenSet)
{
   m_ppPrevious = nullptr;

   m_processingTimeout = true;

   OnTimer(m_active, shuttingDownWhenSet);

   m_processingTimeout = false;

   return m_pNext;
}

TCallbackTimerWheelTimerData *TCallbackTimerWheelTimerData::OnTimer(
   const Data &data,
   const bool shuttingDownWhenSet)
{
   if (!data.pTimer)
   {
      throw CException(
         _T("TCallbackTimerWheelTimerData::OnTimer()"),
         _T("Internal Error: Timer not set"));
   }

   data.pTimer->OnTimerEx(
      reinterpret_cast<IQueueTimers::Handle>(this),
      data.userData,
      shuttingDownWhenSet);

   return m_processingTimeout ? m_pNextTimedout : m_pNext;
}

void TCallbackTimerWheelTimerData::Unlink()
{
   if (m_ppPrevious)
   {
      *m_ppPrevious = nullptr;

      m_ppPrevious = nullptr;
   }
}

void TCallbackTimerWheelTimerData::AddTimedOutTimers(
   TCallbackTimerWheelTimerData *pTimers)
{
   m_pNextTimedout = pTimers;
}

TCallbackTimerWheelTimerData *TCallbackTimerWheelTimerData::PrepareForHandleTimeout()
{
   m_processingTimeout = true;

   m_timedout = m_active;

   m_active.Clear();

   m_pNextTimedout = m_pNext;

   m_pNext = nullptr;

   m_ppPrevious = nullptr;

   return m_pNextTimedout;
}

TCallbackTimerWheelTimerData *TCallbackTimerWheelTimerData::HandleTimeout(
   const bool shuttingDownWhenSet)
{
   auto *pNextTimedout = OnTimer(m_timedout, shuttingDownWhenSet);

   m_timedout.Clear();

   return pNextTimedout;
}

TCallbackTimerWheelTimerData *TCallbackTimerWheelTimerData::TimeoutHandlingComplete()
{
   m_processingTimeout = false;

   auto *pNext = m_pNextTimedout;

   m_pNextTimedout = nullptr;

   return pNext;
}

void TCallbackTimerWheelTimerData::AddToEnd(
   TCallbackTimerWheelTimerData *pTimers)
{
   if (pTimers)
   {
      TCallbackTimerWheelTimerData *pLast = nullptr;

      auto *pThisTimer = this;

      while (pThisTimer)
      {
         pLast = pThisTimer;

         pThisTimer = pThisTimer->m_pNextTimedout;
      }

      if (pLast)
      {
         pLast->AddTimedOutTimers(pTimers);
      }
   }
}

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerWheelTimerData::Data
///////////////////////////////////////////////////////////////////////////////

TCallbackTimerWheelTimerData::Data::Data()
   :  absoluteTimeout(0),
      pTimer(nullptr),
      userData(0)
{
}

TCallbackTimerWheelTimerData::Data::Data(
   const Milliseconds absoluteTimeout_,
   IQueueTimers::Timer &timer,
   const IQueueTimers::UserData userData_)
   :  absoluteTimeout(absoluteTimeout_),
      pTimer(&timer),
      userData(userData_)
{
}

void TCallbackTimerWheelTimerData::Data::Clear()
{
   absoluteTimeout = 0;
   pTimer = nullptr;
   userData = 0;
}

///////////////////////////////////////////////////////////////////////////////
// Static helper functions
///////////////////////////////////////////////////////////////////////////////

static size_t CalculateNumberOfTimers(
   const Milliseconds maximumTimeout,
   const Milliseconds timerGranularity)
{
   return (static_cast<size_t>(maximumTimeout) / timerGranularity) + 1;
}

///////////////////////////////////////////////////////////////////////////////
// Explicit Template instantiation
///////////////////////////////////////////////////////////////////////////////

template class TCallbackTimerWheel<CCallbackTimerWheelDefaultTraits>;

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: CallbackTimerWheel.cpp
///////////////////////////////////////////////////////////////////////////////
