///////////////////////////////////////////////////////////////////////////////
// File: CallbackTimerQueue.cpp
///////////////////////////////////////////////////////////////////////////////
//
// The code in this file is released under the The MIT License (MIT)
//
// Copyright (c) 2008 JetByte Limited.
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

#include "ContainingRecord.h"
#include "CallbackTimerQueue.h"
#include "TickCount64Provider.h"
#include "ToString.h"
#include "Exception.h"
#include "ExceptionLeakPrevention.h"
#include "NullCallbackTimerQueueMonitor.h"
#include "DebugTrace.h"

#include <memory>             // for unique_ptr;

#pragma hdrstop

///////////////////////////////////////////////////////////////////////////////
// Using directives
///////////////////////////////////////////////////////////////////////////////

using std::unique_ptr;

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {

///////////////////////////////////////////////////////////////////////////////
// File level statics
///////////////////////////////////////////////////////////////////////////////

static CNullCallbackTimerQueueMonitor s_monitor;

static const CTickCount64Provider s_tickProvider;

///////////////////////////////////////////////////////////////////////////////
// Constants
///////////////////////////////////////////////////////////////////////////////

static constexpr Milliseconds s_tickCountMax = 0xFFFFFFFF;

static constexpr Milliseconds s_timeoutMax = s_tickCountMax - 1;

///////////////////////////////////////////////////////////////////////////////
// Static members
///////////////////////////////////////////////////////////////////////////////

IQueueTimers::Handle IQueueTimers::InvalidHandleValue = 0;

///////////////////////////////////////////////////////////////////////////////
// CCallbackTimerQueue
///////////////////////////////////////////////////////////////////////////////

template <typename traits>
TCallbackTimerQueue<traits>::TCallbackTimerQueue()
   :  TCallbackTimerQueue(
         s_monitor,
         s_tickProvider)
{
}

template <typename traits>
TCallbackTimerQueue<traits>::TCallbackTimerQueue(
   IMonitorCallbackTimerQueue &monitor)
   :  TCallbackTimerQueue(
         monitor,
         s_tickProvider)
{
}

template <typename traits>
TCallbackTimerQueue<traits>::TCallbackTimerQueue(
   const IProvideTickCount64 &tickProvider)
   :  TCallbackTimerQueue(
         s_monitor,
         tickProvider)
{
}

template <typename traits>
TCallbackTimerQueue<traits>::TCallbackTimerQueue(
   IMonitorCallbackTimerQueue &monitor,
   const IProvideTickCount64 &tickProvider)
   :  TCallbackTimerQueueMonitor<traits>(monitor),
      m_tickProvider(tickProvider),
      m_pTimeoutsToBeHandled(nullptr),
      m_pTimeoutsThatHaveBeenHandled(nullptr),
      m_maxTimeout(s_timeoutMax),
      m_shuttingDown(false)
{
}

template <typename traits>
TCallbackTimerQueue<traits>::~TCallbackTimerQueue()
{
   JETBYTE_CATCH_AND_LOG_ALL_IN_DESTRUCTORS_IF_ENABLED_START

   WaitForShutdownToComplete();

   m_queue.Clear(TimerQueue::ClearFlags::FastAndDirty);

   // No-op when validation is disabled via traits::validateHandles
   ActiveHandles::ClearActiveHandles([&](TimerData *pData) -> void {
      delete pData;

      // No-op when monitoring is disabled via traits::monitor
      Monitor::OnTimerDeleted();
      });

   // Cleanup is a two-step process: WaitForShutdownToComplete() above fires any
   // pending timers (with shuttingDownWhenSet == true) and processes them, and
   // ClearActiveHandles() then deletes every TimerData still tracked in the active
   // handle collection. Note that ClearActiveHandles() is a no-op when handle
   // validation is disabled via the traits; in that configuration handles are not
   // tracked, so timers created with CreateTimer() must be released by the caller
   // (via DestroyTimer()) before the queue is destroyed or their TimerData leaks.

   JETBYTE_CATCH_AND_LOG_ALL_IN_DESTRUCTORS_IF_ENABLED_END
}

template <typename traits>
IQueueTimers::Handle TCallbackTimerQueue<traits>::CreateTimer()
{
   unique_ptr<TimerData> pData(new TimerData());

   // No-op when validation is disabled via traits::validateHandles
   ActiveHandles::AddActiveHandle(*pData.get());

   // No-op when monitoring is disabled via traits::monitor
   Monitor::OnTimerCreated();

   return reinterpret_cast<Handle>(pData.release());
}

template <typename traits>
bool TCallbackTimerQueue<traits>::TimerIsSet(
   const Handle &handle) const
{
   if (handle != IQueueTimers::InvalidHandleValue)
   {
      const TimerData *pData = ValidateHandle(handle);

      return pData->IsSet();
   }

   return false;
}

template <typename traits>
bool TCallbackTimerQueue<traits>::SetTimer(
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
         _T("CCallbackTimerQueue::SetTimer()"),
         _T("Too late, shutting down"));
   }

   if (timeout > m_maxTimeout)
   {
      throw CException(
         _T("CCallbackTimerQueue::SetTimer()"),
         _T("Timeout value is too large, max = ") + ToString(m_maxTimeout));
   }

   TimerData *pData = ValidateHandle(handle);

   const bool wasPending = pData->IsSet();

   bool firstToExpireHasChanged = false;

   if (setTimerIf == SetTimerAlways || !wasPending)
   {
      const bool atLeastOneTimerWasSet = pOptionalFirstToExpireHasChanged ? !m_queue.IsEmpty() : false;

      const ULONGLONG firstTimeoutBeforeChange = atLeastOneTimerWasSet ? m_queue.Begin()->GetTimeout() : 0;

      if (wasPending)
      {
         CancelTimer(pData);
      }

      pData->UpdateData(timer, userData);

      InsertTimer(pData, timeout);

      if (pOptionalFirstToExpireHasChanged)
      {
         firstToExpireHasChanged = true;

         if (atLeastOneTimerWasSet)
         {
            const ULONGLONG firstTimeoutNow = m_queue.Begin()->GetTimeout();

            if (firstTimeoutNow == firstTimeoutBeforeChange)
            {
               firstToExpireHasChanged = false;
            }
         }
      }

      // No-op when monitoring is disabled via traits::monitor
      Monitor::OnTimerSet(wasPending);
   }

   if (pOptionalFirstToExpireHasChanged)
   {
      *pOptionalFirstToExpireHasChanged = firstToExpireHasChanged;
   }

   return wasPending;
}

template <typename traits>
bool TCallbackTimerQueue<traits>::UpdateTimer(
   const Handle &handle,
   Timer &timer,
   const Milliseconds timeout,
   const UserData userData,
   const UpdateTimerIf updateIf,
   bool *pWasUpdated,
   bool *pOptionalFirstToExpireHasChanged)
{
   bool updated = false;

   if (m_shuttingDown)
   {
      throw CException(
         _T("CCallbackTimerQueue::UpdateTimer()"),
         _T("Too late, shutting down"));
   }

   if (timeout > m_maxTimeout)
   {
      throw CException(
         _T("CCallbackTimerQueue::UpdateTimer()"),
         _T("Timeout value is too large, max = ") + ToString(m_maxTimeout));
   }

   TimerData *pData = ValidateHandle(handle);

   const bool wasPending = pData->IsSet();

   const bool atLeastOneTimerWasSet = (m_queue.Size() != 0);

   const ULONGLONG firstTimeoutBeforeChange = atLeastOneTimerWasSet ? m_queue.Begin()->GetTimeout() : 0;

   if (wasPending)
   {
      if (updateIf == UpdateAlwaysNoTimeoutChange)
      {
         updated = true;

         pData->UpdateData(timer, userData);
      }
      else
      {
         const ULONGLONG currentAbsoluteTimeout = pData->GetTimeout();

         const ULONGLONG newAbsoluteTimeout = GetAbsoluteTimeout(*pData, timeout);

         if (updateIf == UpdateAlways ||
            (updateIf == UpdateTimerIfNewTimeIsLater && newAbsoluteTimeout > currentAbsoluteTimeout) ||
            (updateIf == UpdateTimerIfNewTimeIsSooner && newAbsoluteTimeout < currentAbsoluteTimeout))
         {
            updated = true;

            pData->UpdateData(timer, userData);

            // need to cancel and set

            m_queue.Erase(pData);

            InsertTimer(pData, newAbsoluteTimeout);
         }
      }
   }
   else
   {
      pData->UpdateData(timer, userData);

      InsertTimer(pData, timeout);

      updated = true;
   }

   // No-op when monitoring is disabled via traits::monitor
   Monitor::OnTimerUpdated(wasPending, updated);

   if (pWasUpdated)
   {
      *pWasUpdated = updated;
   }

   if (pOptionalFirstToExpireHasChanged)
   {
      bool firstToExpireHasChanged = updated;

      if (updated)
      {
         if (atLeastOneTimerWasSet)
         {
            const ULONGLONG firstTimeoutNow = m_queue.Begin()->GetTimeout();

            if (firstTimeoutNow == firstTimeoutBeforeChange)
            {
               firstToExpireHasChanged = false;
            }
         }
      }

      *pOptionalFirstToExpireHasChanged = firstToExpireHasChanged;
   }

   return wasPending;
}

template <typename traits>
bool TCallbackTimerQueue<traits>::CancelTimer(
   const Handle &handle,
   bool *pOptionalFirstToExpireHasChanged)
{
   if (m_shuttingDown)
   {
      throw CException(
         _T("CCallbackTimerQueue::CancelTimer()"),
         _T("Too late, shutting down"));
   }

   const bool atLeastOneTimerWasSet = pOptionalFirstToExpireHasChanged ? !m_queue.IsEmpty() : false;

   const ULONGLONG firstTimeoutBeforeChange = atLeastOneTimerWasSet ? m_queue.Begin()->GetTimeout() : 0;

   const bool wasPending = CancelTimer(ValidateHandle(handle));

   // No-op when monitoring is disabled via traits::monitor
   Monitor::OnTimerCancelled(wasPending);

   if (pOptionalFirstToExpireHasChanged)
   {
      bool firstToExpireHasChanged = wasPending;

      if (wasPending)
      {
         if (atLeastOneTimerWasSet && !m_queue.IsEmpty())
         {
            const ULONGLONG firstTimeoutNow = m_queue.Begin()->GetTimeout();

            if (firstTimeoutNow == firstTimeoutBeforeChange)
            {
               firstToExpireHasChanged = false;
            }
         }
      }

      *pOptionalFirstToExpireHasChanged = firstToExpireHasChanged;
   }

   return wasPending;
}

template <typename traits>
bool TCallbackTimerQueue<traits>::DestroyTimer(
   Handle &handle,
   bool *pOptionalFirstToExpireHasChanged)
{
   TimerData *pData = ValidateHandle(handle);

   const bool atLeastOneTimerWasSet = pOptionalFirstToExpireHasChanged ? !m_queue.IsEmpty() : false;

   const ULONGLONG firstTimeoutBeforeChange = atLeastOneTimerWasSet ? m_queue.Begin()->GetTimeout() : 0;

   const bool wasPending = CancelTimer(pData);

   handle = InvalidHandleValue;

   // No-op when monitoring is disabled via traits::monitor
   Monitor::OnTimerDestroyed(wasPending);

   if (pData->HasTimedOut())
   {
      pData->SetDeleteAfterTimeout();
   }
   else
   {
      // No-op when validation is disabled via traits::validateHandles
      ActiveHandles::RemoveActiveHandle(*pData, false);

      delete pData;

      // No-op when monitoring is disabled via traits::monitor
      Monitor::OnTimerDeleted();
   }

   if (pOptionalFirstToExpireHasChanged)
   {
      bool firstToExpireHasChanged = wasPending;

      if (wasPending)
      {
         if (atLeastOneTimerWasSet && !m_queue.IsEmpty())
         {
            const ULONGLONG firstTimeoutNow = m_queue.Begin()->GetTimeout();

            if (firstTimeoutNow == firstTimeoutBeforeChange)
            {
               firstToExpireHasChanged = false;
            }
         }
      }

      *pOptionalFirstToExpireHasChanged = firstToExpireHasChanged;
   }

   return wasPending;
}

template <typename traits>
void TCallbackTimerQueue<traits>::SetTimer(
   Timer &timer,
   const Milliseconds timeout,
   const UserData userData,
   bool *pOptionalFirstToExpireHasChanged)
{
   if (m_shuttingDown)
   {
      throw CException(
         _T("CCallbackTimerQueue::SetTimer()"),
         _T("Too late, shutting down"));
   }

   if (timeout > m_maxTimeout)
   {
      throw CException(
         _T("CCallbackTimerQueue::SetTimer()"),
         _T("Timeout value is too large, max = ") + ToString(m_maxTimeout));
   }

   const bool atLeastOneTimerWasSet = pOptionalFirstToExpireHasChanged ? !m_queue.IsEmpty() : false;

   const ULONGLONG firstTimeoutBeforeChange = atLeastOneTimerWasSet ? m_queue.Begin()->GetTimeout() : 0;

   unique_ptr<TimerData> pData(new TimerData(timer, userData));

   // No-op when validation is disabled via traits::validateHandles
   ActiveHandles::AddActiveHandle(*pData);

   // No-op when monitoring is disabled via traits::monitor
   Monitor::OnTimerCreated();

   InsertTimer(pData.release(), timeout);

   // No-op when monitoring is disabled via traits::monitor
   Monitor::OnOneOffTimerSet();

   if (pOptionalFirstToExpireHasChanged)
   {
      bool firstToExpireHasChanged = true;

      if (atLeastOneTimerWasSet)
      {
         const ULONGLONG firstTimeoutNow = m_queue.Begin()->GetTimeout();

         if (firstTimeoutNow == firstTimeoutBeforeChange)
         {
            firstToExpireHasChanged = false;
         }
      }

      *pOptionalFirstToExpireHasChanged = firstToExpireHasChanged;
   }
}

template <typename traits>
Milliseconds TCallbackTimerQueue<traits>::GetMaximumTimeout() const
{
   return m_maxTimeout;
}

template <typename traits>
ULONGLONG TCallbackTimerQueue<traits>::GetAbsoluteTimeout(
   TimerData &data,
   const Milliseconds timeout) const
{
   const ULONGLONG now = m_tickProvider.GetTickCount64();

   const ULONGLONG absoluteTimeout = now + timeout;

   if (absoluteTimeout < now)
   {
      data.ClearTimer();

      throw CException(
         _T("CCallbackTimerQueue::GetAbsoluteTimeout()"),
         _T("Timeout will extend beyond the wrap point of GetTickCount64(). ")
         _T("Well done at having your machine running for this long, ")
         _T("but this is outside of our specificiation..."));
   }

   return absoluteTimeout;
}

template <typename traits>
void TCallbackTimerQueue<traits>::InsertTimer(
   TimerData * const pData,
   const Milliseconds timeout)
{
   const ULONGLONG absoluteTimeout = GetAbsoluteTimeout(*pData, timeout);

   InsertTimer(pData, absoluteTimeout);
}

template <typename traits>
void TCallbackTimerQueue<traits>::InsertTimer(
   TimerData * const pData,
   const ULONGLONG absoluteTimeout)
{
   pData->SetTimer(absoluteTimeout);

   m_queue.Insert(pData);
}

template <typename traits>
typename TCallbackTimerQueue<traits>::TimerData *TCallbackTimerQueue<traits>::ValidateHandle(
   const Handle &handle) const
{
   if (!handle)
   {
      throw CException(
         _T("CCallbackTimerQueue::ValidateHandle()"),
         _T("Invalid timer handle: handle is null"));
   }

   auto *pData = reinterpret_cast<TimerData *>(handle);

   // No-op when validation is disabled via traits::validateHandles
   ActiveHandles::ValidateHandle(*pData);

   if (pData->DeleteAfterTimeout())
   {
      // The following warning is generated when /Wp64 is set in a 32bit build. At present, I think
      // it's due to some confusion, and even if it isn't then it's not that crucial...
      #pragma warning(push, 4)
      #pragma warning(disable: 4244)
      throw CException(
         _T("CCallbackTimerQueue::ValidateHandle()"),
         _T("Invalid timer handle: ") + ToString(handle));
      #pragma warning(pop)
   }

   return pData;
}

template <typename traits>
bool TCallbackTimerQueue<traits>::CancelTimer(
   TimerData *pData)
{
   bool wasPending = false;

   if (pData->IsSet())
   {
      m_queue.Erase(pData);

      pData->ClearTimer();

      wasPending = true;
   }

   return wasPending;
}

template <typename traits>
void TCallbackTimerQueue<traits>::BeginShutdown()
{
   BeginShutdown(*this);
}

template <typename traits>
bool TCallbackTimerQueue<traits>::WaitForShutdownToComplete(
   const Milliseconds timeout)
{
   return WaitForShutdownToComplete(*this, timeout);
}

template <typename traits>
void TCallbackTimerQueue<traits>::BeginShutdown(
   IHandleTimerQueueTimeouts &timeoutHandler)
{
   if (m_shuttingDown.ToggleIfFalse())
   {
      timeoutHandler.BeginTimeoutHandling();
   }
}

template <typename traits>
bool TCallbackTimerQueue<traits>::WaitForShutdownToComplete(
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
Milliseconds TCallbackTimerQueue<traits>::GetNextTimeout()
{
   Milliseconds timeUntilTimeout = INFINITE;

   typename TimerQueue::Iterator it = m_queue.Begin();

   if (it != m_queue.End())
   {
      const ULONGLONG now = m_tickProvider.GetTickCount64();

      const ULONGLONG timeout = it->GetTimeout();

      const ULONGLONG ticksUntilTimeout = timeout - now;

      if (ticksUntilTimeout > s_timeoutMax)
      {
         timeUntilTimeout = 0;
      }
      else
      {
         timeUntilTimeout = static_cast<Milliseconds>(ticksUntilTimeout);
      }
   }

   return timeUntilTimeout;
}

template <typename traits>
bool TCallbackTimerQueue<traits>::BeginTimeoutHandling()
{
   bool newTimeouts = false;

   CLockableObject::Owner lock(m_lock);

   if (0 == GetNextTimeout() || m_shuttingDown)
   {
      // Scan to the end of any existing timers...

      TimerData *pLastTimer = nullptr;

      TimerData *pTimer = m_pTimeoutsToBeHandled;

      while (pTimer)
      {
         pLastTimer = pTimer;

         pTimer = pTimer->GetNext();
      }

      // collect any new timers that we should collect...

      typename TimerQueue::NodeCollection timers;

      while (!m_queue.IsEmpty())
      {
         m_queue.RemoveAll(m_queue.Begin(), timers);

         // PrepareForHandleTimeout() below snapshots each timer's active data into its
         // 'timed out' copy, so that a SetTimer call that occurs after this call returns
         // but before HandleTimeouts() fires the timer cannot alter the timeout/user data
         // that is about to be delivered...

         // Need to remove all of these timers from the NodeCollection before traversing them and firing them
         // as they cannot be set again if they are still in the collection...

         pTimer = timers.Pop();

         if (pTimer)
         {
            newTimeouts = true;
         }

         while (pTimer)
         {
            pTimer->PrepareForHandleTimeout();

            // Store the timeouts that we need to handle in an invasive singly
            // linked list of timers...

            if (pLastTimer)
            {
               pLastTimer->PushNext(pTimer);
            }
            else
            {
               m_pTimeoutsToBeHandled = pTimer;
            }

            pLastTimer = pTimer;

            pTimer = timers.Pop();
         }

         if (!m_shuttingDown)
         {
            // only take the current timers if we're not shutting down...

            break;
         }
      }
   }

   return newTimeouts;
}

template <typename traits>
size_t TCallbackTimerQueue<traits>::HandleTimeouts()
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
      pTimers->HandleTimeout(m_shuttingDown);

      // No-op when monitoring is disabled via traits::monitor
      Monitor::OnTimer();

      timersHandled++;

      pTimers = pTimers->GetNext();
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
void TCallbackTimerQueue<traits>::EndTimeoutHandling()
{
   CLockableObject::Owner lock(m_lock);

   TimerData *pTimer = m_pTimeoutsThatHaveBeenHandled;

   m_pTimeoutsThatHaveBeenHandled = nullptr;

   while (pTimer)
   {
      TimerData *pNextTimer = pTimer->PopNext();

      if (pTimer->DeleteAfterTimeout())
      {
         // No-op when validation is disabled via traits::validateHandles
         ActiveHandles::RemoveActiveHandle(*pTimer, false);

         delete pTimer;

         // No-op when monitoring is disabled via traits::monitor
         Monitor::OnTimerDeleted();
      }
      else
      {
         pTimer->TimeoutHandlingComplete();
      }

      pTimer = pNextTimer;
   }
}

///////////////////////////////////////////////////////////////////////////////
// CCallbackTimerQueue::TimerData
///////////////////////////////////////////////////////////////////////////////

template <typename traits>
TCallbackTimerQueueTimerData<traits>::TCallbackTimerQueueTimerData()
   :  m_deleteAfterTimeout(false),
      m_processingTimeout(false),
      m_pNext(nullptr)
{
}

template <typename traits>
TCallbackTimerQueueTimerData<traits>::TCallbackTimerQueueTimerData(
   Timer &timer,
   const UserData userData)
   :  m_active(timer, userData),
      m_deleteAfterTimeout(true),
      m_processingTimeout(false),
      m_pNext(nullptr)
{
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::PushNext(
   TCallbackTimerQueueTimerData<traits> *pNext)
{
   if (m_pNext)
   {
      throw CException(
         _T("CCallbackTimerQueue::TimerData::PushNext()"),
         _T("Internal Error: Next is already set"));
   }

   m_pNext = pNext;
}

template <typename traits>
TCallbackTimerQueueTimerData<traits> *TCallbackTimerQueueTimerData<traits>::GetNext() const
{
   return m_pNext;
}

template <typename traits>
TCallbackTimerQueueTimerData<traits> *TCallbackTimerQueueTimerData<traits>::PopNext()
{
   auto *pNext = m_pNext;

   m_pNext = nullptr;

   return pNext;
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::UpdateData(
   Timer &timer,
   const UserData userData)
{
   if (m_deleteAfterTimeout)
   {
      throw CException(
         _T("CCallbackTimerQueue::TimerData::UpdateData()"),
         _T("Internal Error: Can't update one shot timers or timers pending deletion"));
   }

   m_active.pTimer = &timer;
   m_active.userData = userData;
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::SetTimer(
   const ULONGLONG absoluteTimeout)
{
   m_active.absoluteTimeout = absoluteTimeout;
}

template <typename traits>
ULONGLONG TCallbackTimerQueueTimerData<traits>::GetTimeout() const
{
   return m_active.absoluteTimeout;
}

template <typename traits>
bool TCallbackTimerQueueTimerData<traits>::IsSet() const
{
   return (m_active.pTimer != nullptr);
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::ClearTimer()
{
   m_active.Clear();
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::OnTimer(
   const Data &data,
   const bool shuttingDown)
{
   if (!data.pTimer)
   {
      throw CException(
         _T("CCallbackTimerQueue::TimerData::OnTimer()"),
         _T("Internal Error: Timer not set"));
   }

   data.pTimer->OnTimerEx(
      reinterpret_cast<IQueueTimers::Handle>(this),
      data.userData,
      shuttingDown);
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::PrepareForHandleTimeout()
{
   m_processingTimeout = true;

   m_timedout = m_active;

   m_active.Clear();
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::HandleTimeout(
   const bool shuttingDownWhenSet)
{
   OnTimer(m_timedout, shuttingDownWhenSet);

   m_timedout.Clear();
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::TimeoutHandlingComplete()
{
   m_processingTimeout = false;
}

template <typename traits>
bool TCallbackTimerQueueTimerData<traits>::DeleteAfterTimeout() const
{
   return m_deleteAfterTimeout;
}

template <typename traits>
bool TCallbackTimerQueueTimerData<traits>::HasTimedOut() const
{
   return m_processingTimeout;
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::SetDeleteAfterTimeout()
{
   m_deleteAfterTimeout = true;
}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::AddToEnd(
   TCallbackTimerQueueTimerData<traits> *pTimers)
{
   if (pTimers)
   {
      TCallbackTimerQueueTimerData<traits> *pLast = nullptr;

      TCallbackTimerQueueTimerData<traits> *pThisTimer = this;

      while (pThisTimer)
      {
         pLast = pThisTimer;

         pThisTimer = pThisTimer->GetNext();
      }

      if (pLast)
      {
         pLast->PushNext(pTimers);
      }
   }
}

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerQueueTimerData::Data
///////////////////////////////////////////////////////////////////////////////

template <typename traits>
TCallbackTimerQueueTimerData<traits>::Data::Data()
   :  pTimer(nullptr),
      userData(0),
      absoluteTimeout(0)
{

}

template <typename traits>
TCallbackTimerQueueTimerData<traits>::Data::Data(
   Timer &timer,
   const UserData userData_)
   :  pTimer(&timer),
      userData(userData_),
      absoluteTimeout(0)
{

}

template <typename traits>
void TCallbackTimerQueueTimerData<traits>::Data::Clear()
{
   pTimer = nullptr;
   userData = 0;
   absoluteTimeout = 0;
}

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerQueueTimerData::TimerDataIntrusiveMultiMapNodeKeyAccessor
///////////////////////////////////////////////////////////////////////////////

template <typename traits>
ULONGLONG TCallbackTimerQueueTimerData<traits>::TimerDataIntrusiveMultiMapNodeKeyAccessor::GetKeyFromT(
   const TCallbackTimerQueueTimerData<traits> *pNode)
{
   return pNode->GetTimeout();
}

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerQueueTimerData::TimerDataIntrusiveMultiMapNodeAccessor
///////////////////////////////////////////////////////////////////////////////

template <typename traits>
CIntrusiveMultiMapNode * TCallbackTimerQueueTimerData<traits>::TimerDataIntrusiveMultiMapNodeAccessor::GetNodeFromT(
   const TCallbackTimerQueueTimerData<traits> *pData)
{
   CIntrusiveMultiMapNode *pNode = nullptr;

   if (pData)
   {
      pNode = &const_cast<ThisType *>(pData)->m_timerQueueNode;
   }

   return pNode;
}

template <typename traits>
TCallbackTimerQueueTimerData<traits> *TCallbackTimerQueueTimerData<traits>::TimerDataIntrusiveMultiMapNodeAccessor::GetTFromNode(
   const CIntrusiveMultiMapNode *pNode)
{
   ThisType *pData = nullptr;

   if (pNode)
   {
      JETBYTE_WARNING_SUPPRESS_CAST_ALIGN

      pData = CONTAINING_RECORD(const_cast<CIntrusiveMultiMapNode *>(pNode), ThisType, m_timerQueueNode);

      JETBYTE_WARNING_SUPPRESS_POP
   }

   return pData;
}

template <typename traits>
TCallbackTimerQueueTimerData<traits> *TCallbackTimerQueueTimerData<traits>::TimerDataIntrusiveMultiMapNodeAccessor::GetTFromNode(
   const CIntrusiveRedBlackTreeNode *pNode)
{
   ThisType *pData = nullptr;

   if (pNode)
   {
      JETBYTE_WARNING_SUPPRESS_CAST_ALIGN

      pData = CONTAINING_RECORD(const_cast<CIntrusiveMultiMapNode *>(static_cast<const CIntrusiveMultiMapNode *>(pNode)), ThisType, m_timerQueueNode);

      JETBYTE_WARNING_SUPPRESS_POP
   }

   return pData;
}

///////////////////////////////////////////////////////////////////////////////
// Explicit instantiation
///////////////////////////////////////////////////////////////////////////////

template class TCallbackTimerQueue<CCallbackTimerQueueDefaultTraits>;

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: CallbackTimerQueue.cpp
///////////////////////////////////////////////////////////////////////////////
