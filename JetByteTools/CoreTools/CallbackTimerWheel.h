#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: CallbackTimerWheel.h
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

#include "JetByteTools/Admin/EmptyBaseOptimisation.h"

#include "Types.h"
#include "CallbackTimerWheelMonitor.h"
#include "CallbackTimerWheelHandleValidation.h"
#include "ISupportTimerQueueFacade.h"
#include "IntrusiveSet.h"
#include "AtomicBool.h"
#include "LockableObject.h"
#include "IntrusiveSetNode.h"

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {

///////////////////////////////////////////////////////////////////////////////
// Classes defined in other files...
///////////////////////////////////////////////////////////////////////////////

class IProvideTickCount;
class IMonitorCallbackTimerQueue;

///////////////////////////////////////////////////////////////////////////////
// Standard traits
///////////////////////////////////////////////////////////////////////////////

struct CCallbackTimerWheelDefaultTraits
{
   #if (JETBYTE_PERF_TIMER_WHEEL_MONITORING == 1)
   static constexpr bool monitor = true;
   #else
   static constexpr bool monitor = false;
   #endif

   #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES == 1)
   static constexpr bool validateHandles = true;
   #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_NOISY_FAILURE == 1)
   static constexpr bool validateHandlesNoisyFailure = true;
   #else
   static constexpr bool validateHandlesNoisyFailure = false;
   #endif
   #if (JETBYTE_PERF_TIMER_WHEEL_VALIDATE_HANDLES_DUMP_ON_FAILURE == 1)
   static constexpr bool validateHandlesDumpOnFailure = true;
   #else
   static constexpr bool validateHandlesDumpOnFailure = false;
   #endif
   #else
   static constexpr bool validateHandles = false;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
   #endif

   #if (JETBYTE_PERF_TIMER_WHEEL_HANDLE_ALL_TIMERS_IN_BEGIN_TIMEOUT_HANDLING == 1)
   static constexpr bool beginTimeoutHandlesAllInOneCall = true;
   #else
   static constexpr bool beginTimeoutHandlesAllInOneCall = false;
   #endif
};

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerWheelTimerData
//
// The CIntrusiveSetNode base is conditional on validateHandles: when handle
// validation is enabled the node base is present (so the intrusive set can
// store TimerData by address); when disabled the base is empty and the node
// overhead is eliminated entirely.
///////////////////////////////////////////////////////////////////////////////

struct TCallbackTimerWheelTimerDataEmptyBase {};

template <bool validateHandles>
class TCallbackTimerWheelTimerData : private std::conditional_t<validateHandles, CIntrusiveSetNode, TCallbackTimerWheelTimerDataEmptyBase>
{
   public :

      template <class TCallbackTimerWheelTimerData> friend class TIntrusiveRedBlackTreeNodeIsBaseClass;

      typedef IQueueTimers::Timer Timer;
      typedef IQueueTimers::UserData UserData;

      TCallbackTimerWheelTimerData();

      TCallbackTimerWheelTimerData(
         Milliseconds absoluteTimeout,
         Timer &timer,
         UserData userData);

      TCallbackTimerWheelTimerData(
         const TCallbackTimerWheelTimerData &rhs) = delete;

      TCallbackTimerWheelTimerData &operator=(
         const TCallbackTimerWheelTimerData &rhs) = delete;

      bool DeleteAfterTimeout() const;

      bool TimerIsSet() const;

      Milliseconds GetAbsoluteTimeout() const;

      bool CancelTimer();

      void UpdateData(
         Timer &timer,
         UserData userData);

      void SetTimer(
         Milliseconds timeout,
         TCallbackTimerWheelTimerData **ppPrevious,
         TCallbackTimerWheelTimerData *pNext);

      bool HasTimedOut() const;

      void SetDeleteAfterTimeout();

      TCallbackTimerWheelTimerData *OnTimer(
         bool shuttingDownWhenSet);

      void Unlink();

      void AddTimedOutTimers(
         TCallbackTimerWheelTimerData *pTimers);

      TCallbackTimerWheelTimerData *PrepareForHandleTimeout();

      TCallbackTimerWheelTimerData *HandleTimeout(
         bool shuttingDownWhenSet);

      TCallbackTimerWheelTimerData *TimeoutHandlingComplete();

      void AddToEnd(
         TCallbackTimerWheelTimerData *pTimers);

   private :

      TCallbackTimerWheelTimerData **m_ppPrevious;

      TCallbackTimerWheelTimerData *m_pNext;

      TCallbackTimerWheelTimerData *m_pNextTimedout;

      struct Data
      {
         Data();

         Data(
            Milliseconds absoluteTimeout,
            Timer &timer,
            UserData userData);

         void Clear();

         Milliseconds absoluteTimeout;

         Timer *pTimer;

         UserData userData;
      };

      TCallbackTimerWheelTimerData *OnTimer(
         const Data &data,
         bool shuttingDownWhenSet);

      Data m_active;

      Data m_timedout;

      bool m_processingTimeout;

      bool m_deleteAfterTimeout;
};

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerWheel
///////////////////////////////////////////////////////////////////////////////

/// \note Threading model: Like CCallbackTimerQueue, this class is deliberately
/// NOT thread-safe. It is an alternative single-threaded core implementation of
/// the timer-queue facility - a bucket-array "timer wheel" rather than a
/// red-black-tree queue. Its timer-management methods (CreateTimer, SetTimer,
/// UpdateTimer, CancelTimer, DestroyTimer, TimerIsSet) perform no internal
/// synchronization and must be called from one single thread, typically the same
/// thread that drives timeout handling.
/// For multi-threaded use, wrap an instance in CThreadedCallbackTimerQueue, which
/// serializes all access with an internal lock and runs timeout handling on a
/// dedicated background thread. Because CThreadedCallbackTimerQueue accepts any
/// ISupportTimerQueueFacade, CCallbackTimerQueue and TCallbackTimerWheel are
/// interchangeable cores behind the same thread-safe facade.
///
/// \note Performance: The timer wheel offers O(1) amortised insert/cancel at a
/// fixed granularity, versus O(log n) for the red-black-tree based
/// CCallbackTimerQueue. CAVEAT: when the traits' validateHandles constant is
/// enabled (the default), every handle is validated against an intrusive set
/// (TIntrusiveSet<TimerData>, itself a red-black tree), which adds an O(log n)
/// lookup per operation. The true O(1) advantage therefore only holds with
/// handle validation disabled. Benchmark both configurations before choosing
/// the wheel over the tree on performance grounds.
///
/// \ingroup Timers

template <typename traits>
class JETBYTE_EMPTY_BASE_OPTIMISATION TCallbackTimerWheel :
   public ISupportTimerQueueFacade,
   private TCallbackTimerWheelMonitor<traits>,
   private TCallbackTimerWheelHandleValidation<traits, TCallbackTimerWheelTimerData<traits::validateHandles> >
{
   public :

      typedef TCallbackTimerWheelMonitor<traits> Monitor;

      typedef TCallbackTimerWheelHandleValidation<traits, TCallbackTimerWheelTimerData<traits::validateHandles> > ActiveHandles;

      typedef TCallbackTimerWheelTimerData<traits::validateHandles> TimerData;

      typedef CLockableObject LockType;

      typedef traits Traits;

      explicit TCallbackTimerWheel(
         Milliseconds maximumTimeout);

      explicit TCallbackTimerWheel(
         IMonitorCallbackTimerQueue &monitor,
         Milliseconds maximumTimeout);

      TCallbackTimerWheel(
         Milliseconds maximumTimeout,
         Milliseconds timerGranularity);

      TCallbackTimerWheel(
         IMonitorCallbackTimerQueue &monitor,
         Milliseconds maximumTimeout,
         Milliseconds timerGranularity);

      TCallbackTimerWheel(
         Milliseconds maximumTimeout,
         const IProvideTickCount &tickCountProvider);

      TCallbackTimerWheel(
         IMonitorCallbackTimerQueue &monitor,
         Milliseconds maximumTimeout,
         const IProvideTickCount &tickCountProvider);

      TCallbackTimerWheel(
         Milliseconds maximumTimeout,
         Milliseconds timerGranularity,
         const IProvideTickCount &tickCountProvider);

      TCallbackTimerWheel(
         IMonitorCallbackTimerQueue &monitor,
         Milliseconds maximumTimeout,
         Milliseconds timerGranularity,
         const IProvideTickCount &tickCountProvider);

      TCallbackTimerWheel(
         const TCallbackTimerWheel &rhs) = delete;

      ~TCallbackTimerWheel() override;

      TCallbackTimerWheel &operator=(
         const TCallbackTimerWheel &rhs) = delete;

      // Implement IHandleTimerQueueTimeouts

      Milliseconds GetNextTimeout() override;

      bool BeginTimeoutHandling() override;

      size_t HandleTimeouts() override;

      void EndTimeoutHandling() override;

      // Implement IManageTimerQueue

      void BeginShutdown() override;

      bool WaitForShutdownToComplete(
         Milliseconds timeout = INFINITE) override;

      // Implement IQueueTimers

      Handle CreateTimer() override;

      bool TimerIsSet(
         const Handle &handle) const override;

      bool SetTimer(
         const Handle &handle,
         Timer &timer,
         Milliseconds timeout,
         UserData userData,
         SetTimerIf setTimerIf = SetTimerAlways,
         bool *pOptionalFirstToExpireHasChanged = nullptr) override;

      bool UpdateTimer(
         const Handle &handle,
         Timer &timer,
         Milliseconds timeout,
         UserData userData,
         UpdateTimerIf updateIf = UpdateAlways,
         bool *pWasUpdated = nullptr,
         bool *pOptionalFirstToExpireHasChanged = nullptr) override;

      bool CancelTimer(
         const Handle &handle,
         bool *pOptionalFirstToExpireHasChanged = nullptr) override;

      bool DestroyTimer(
         Handle &handle,
         bool *pOptionalFirstToExpireHasChanged = nullptr) override;

      using IQueueTimers::DestroyTimer;

      void SetTimer(
         Timer &timer,
         Milliseconds timeout,
         UserData userData,
         bool *pOptionalFirstToExpireHasChanged = nullptr) override;

      Milliseconds GetMaximumTimeout() const override;

   private :

      // Implement ISupportTimerQueueFacade

      void BeginShutdown(
         IHandleTimerQueueTimeouts &timeoutHandler) override;

      bool WaitForShutdownToComplete(
         IHandleTimerQueueTimeouts &timeoutHandler,
         Milliseconds timeout = INFINITE) override;

      Milliseconds CalculateTimeout(
         Milliseconds timeout);

      Handle OnTimerCreated(
         const TimerData *pData);

      void InsertTimer(
         Milliseconds timeout,
         TimerData &data,
         bool wasPending,
         size_t previousOffset,
         bool *pOptionalFirstToExpireHasChanged);

      static TimerData **CreateTimerWheel(
         size_t numTimers);

      TimerData &ValidateHandle(
         const Handle &handle) const;

      TimerData **GetFirstTimerSet() const;

      void OnTimerCancelled();

      TimerData *GetTimersToProcess(
         Milliseconds now);

      TimerData *GetAllTimersToProcess(
         Milliseconds now);

      TimerData **GetTimerAtOffset(
         size_t offset) const;

      TimerData *PrepareTimersForHandleTimeout(
         TimerData *pTimers);

      const size_t m_numTimers;

      const IProvideTickCount &m_tickCountProvider;

      const Milliseconds m_maximumTimeout;

      const Milliseconds m_timerGranularity;

      Milliseconds m_currentTime;

      CAtomicBool m_shuttingDown;

      TimerData **m_pTimersStart;

      TimerData **m_pTimersEnd;

      TimerData **m_pNow;

      TimerData **m_pFirstTimerSetHint;

      size_t m_numTimersSet;

      TimerData *m_pTimeoutsToBeHandled;

      TimerData *m_pTimeoutsThatHaveBeenHandled;

      LockType m_lock;
};

typedef TCallbackTimerWheel<CCallbackTimerWheelDefaultTraits> CCallbackTimerWheel;

extern template class TCallbackTimerWheel<CCallbackTimerWheelDefaultTraits>;

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: CallbackTimerWheel.h
///////////////////////////////////////////////////////////////////////////////
