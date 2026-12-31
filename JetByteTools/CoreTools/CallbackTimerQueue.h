#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: CallbackTimerQueue.h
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

#include "JetByteTools/Admin/EmptyBaseOptimisation.h"

#include "ISupportTimerQueueFacade.h"

#include "CallbackTimerQueueMonitor.h"
#include "CallbackTimerQueueHandleValidation.h"

#include "IntrusiveMultiMap.h"
#include "IntrusiveSet.h"
#include "AtomicBool.h"
#include "LockableObject.h"

#include <type_traits>

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {

///////////////////////////////////////////////////////////////////////////////
// Classes defined in other files...
///////////////////////////////////////////////////////////////////////////////

class IProvideTickCount64;
class IMonitorCallbackTimerQueue;

///////////////////////////////////////////////////////////////////////////////
// CCallbackTimerQueueDefaultTraits
///////////////////////////////////////////////////////////////////////////////

struct CCallbackTimerQueueDefaultTraits
{
   #if (JETBYTE_PERF_TIMER_QUEUE_MONITORING == 1)
   static constexpr bool monitor = true;
   #else
   static constexpr bool monitor = false;
   #endif

   #if (JETBYTE_PERF_TIMER_QUEUE_VALIDATE_HANDLES == 1)
   static constexpr bool validateHandles = true;
   #if (JETBYTE_PERF_TIMER_QUEUE_VALIDATE_HANDLES_NOISY_FAILURE == 1)
   static constexpr bool validateHandlesNoisyFailure = true;
   #else
   static constexpr bool validateHandlesNoisyFailure = false;
   #endif
   #if (JETBYTE_PERF_TIMER_QUEUE_VALIDATE_HANDLES_DUMP_ON_FAILURE == 1)
   static constexpr bool validateHandlesDumpOnFailure = true;
   #else
   static constexpr bool validateHandlesDumpOnFailure = false;
   #endif
   #else
   static constexpr bool validateHandles = false;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
   #endif
};

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerQueueTimerData
//
// The CIntrusiveRedBlackTreeNode base is conditional on validateHandles: when
// handle validation is enabled the node base is present (so the intrusive set
// can store TimerData by address); when disabled the base is empty and the node
// overhead is eliminated entirely.
///////////////////////////////////////////////////////////////////////////////

struct TCallbackTimerQueueTimerDataEmptyBase {};

template <typename traits>
class TCallbackTimerQueueTimerData : private std::conditional_t<traits::validateHandles, CIntrusiveRedBlackTreeNode, TCallbackTimerQueueTimerDataEmptyBase>
{
   public :

      template <class TCallbackTimerQueueTimerData> friend class TIntrusiveRedBlackTreeNodeIsBaseClass;

      typedef IQueueTimers::Timer Timer;
      typedef IQueueTimers::UserData UserData;

      typedef TCallbackTimerQueueTimerData<traits> ThisType;

      TCallbackTimerQueueTimerData();

      TCallbackTimerQueueTimerData(
         Timer &timer,
         UserData userData);

      void UpdateData(
         Timer &timer,
         UserData userData);

      void SetTimer(
         ULONGLONG absoluteTimeout);

      ULONGLONG GetTimeout() const;

      bool IsSet() const;

      void ClearTimer();

      void PrepareForHandleTimeout();

      void HandleTimeout(
         bool shuttingDownWhenSet);

      bool DeleteAfterTimeout() const;

      bool HasTimedOut() const;

      void SetDeleteAfterTimeout();

      void TimeoutHandlingComplete();

      void PushNext(
         TCallbackTimerQueueTimerData *pNext);

      TCallbackTimerQueueTimerData *GetNext() const;

      TCallbackTimerQueueTimerData *PopNext();

      void AddToEnd(
         TCallbackTimerQueueTimerData *pTimers);

      class TimerDataIntrusiveMultiMapNodeKeyAccessor
      {
         public:

            static ULONGLONG GetKeyFromT(
               const TCallbackTimerQueueTimerData<traits> *pNode);
      };

      class TimerDataIntrusiveMultiMapNodeAccessor
      {
         public:

            static CIntrusiveMultiMapNode* GetNodeFromT(
               const TCallbackTimerQueueTimerData<traits> *pData);

            static TCallbackTimerQueueTimerData<traits> *GetTFromNode(
               const CIntrusiveMultiMapNode* pNode);

            static TCallbackTimerQueueTimerData<traits> *GetTFromNode(
               const CIntrusiveRedBlackTreeNode* pNode);
      };


   private :

      struct Data
      {
         Data();

         Data(
            Timer &timer,
            UserData userData);

         void Clear();

         Timer *pTimer;

         UserData userData;

         ULONGLONG absoluteTimeout;
      };

      void OnTimer(
         const Data &data,
         bool shuttingDownWhenSet);

      Data m_active;

      Data m_timedout;

      bool m_deleteAfterTimeout;

      bool m_processingTimeout;

      // For storing in the active handles collection we need a
      // node.

      CIntrusiveMultiMapNode m_timerQueueNode;

      // When processing timers we need to chain them together after removing
      // them from the timer queue. We can't reuse the timer queue node
      // so we link them in an invasive singly linked list using m_pNext

      TCallbackTimerQueueTimerData *m_pNext;
};

///////////////////////////////////////////////////////////////////////////////
// CCallbackTimerQueue
///////////////////////////////////////////////////////////////////////////////

/// A class that manages a group of timers that implement IQueueTimers::Timer
/// and which have their IQueueTimers::Timer::OnTimer() method called when the
/// timer expires. You must manually manage the handling and processing of
/// timeouts by calling IHandleTimerQueueTimeouts::BeginTimeoutHandling() every
/// ISupportTimerQueueFacade::GetNextTimeout() milliseconds.
/// See <a href="http://www.lenholgate.com/archives/000342.html">here</a> for
/// more details.
/// Note: the maximum timeout that you can set is 4294967294ms as 0xFFFFFFF is
/// reserved as 'INFINITE' i.e. a timer that never expires. Internally the code
/// uses an unsigned 64 bit counter which will wrap in around 584942417.4 years
/// from the creation of the timer queue. You cannot set a timer that crosses
/// this wrap point and an exception will be thrown. GetMaximumTimeout() does
/// not report the reducing maximum timeout as the wrap point approaches, it
/// will always return 4294967294ms.
/// 
/// \note Threading model: This class is deliberately NOT thread-safe. It is the
/// single-threaded core of the timer-queue facility and performs no internal
/// synchronization on its timer-management methods (CreateTimer, SetTimer,
/// UpdateTimer, CancelTimer, DestroyTimer, TimerIsSet). All of its public methods
/// - including the timeout-handling methods (BeginTimeoutHandling, HandleTimeouts,
/// EndTimeoutHandling, GetNextTimeout) - must be called from one single thread.
/// For multi-threaded use, wrap an instance in CThreadedCallbackTimerQueue, which
/// serializes all access with an internal lock and runs timeout handling on a
/// dedicated background thread. That facade - not this class - is the supported
/// entry point when timers may be touched from more than one thread.
/// 
/// \note Memory model: m_shuttingDown is a CAtomicBool whose ToggleIfFalse() is
/// a compare-exchange (seq-cst on Windows via InterlockedCompareExchange), so
/// the once-only BeginTimeoutHandling gate is correct. However, the timer
/// MANAGEMENT methods are NOT synchronised against each other - they rely on the
/// single-thread contract (or the CThreadedCallbackTimerQueue facade) for
/// ordering. Do not treat the atomic flag as a general-purpose thread-safe
/// shutdown: concurrent BeginShutdown() calls are safe for the flag itself, but
/// concurrent management calls remain undefined behaviour.
///
/// \ingroup Timers

template <typename traits>
class JETBYTE_EMPTY_BASE_OPTIMISATION TCallbackTimerQueue :
   public ISupportTimerQueueFacade,
   private TCallbackTimerQueueMonitor<traits>,
   private TCallbackTimerQueueHandleValidation<traits, TCallbackTimerQueueTimerData<traits> >
{
   public :

      typedef TCallbackTimerQueueMonitor<traits> Monitor;

      typedef TCallbackTimerQueueHandleValidation<traits, TCallbackTimerQueueTimerData<traits> > ActiveHandles;

      typedef TCallbackTimerQueueTimerData<traits> TimerData;

      typedef CLockableObject LockType;

      typedef TIntrusiveMultiMap<
         TimerData,
         ULONGLONG,
         typename TimerData::TimerDataIntrusiveMultiMapNodeKeyAccessor,
         std::less<>,
         typename TimerData::TimerDataIntrusiveMultiMapNodeAccessor> TimerQueue;

      typedef traits Traits;

      /// Create a timer queue.

      TCallbackTimerQueue();

      /// Create a timer queue and monitor it with the supplied monitor.

      explicit TCallbackTimerQueue(
         IMonitorCallbackTimerQueue &monitor);

      /// Create a timer queue that uses the provided instance of
      /// IProvideTickCount64 to obtain its tick counts rather than getting
      /// them directly from the system.

      explicit TCallbackTimerQueue(
         const IProvideTickCount64 &tickProvider);

      /// Create a timer queue that uses the provided instance of
      /// IProvideTickCount64 to obtain its tick counts rather than getting
      /// them directly from the system. Monitor it with the supplied monitor.

      TCallbackTimerQueue(
         IMonitorCallbackTimerQueue &monitor,
         const IProvideTickCount64 &tickProvider);

      TCallbackTimerQueue(
         const TCallbackTimerQueue &rhs) = delete;

      ~TCallbackTimerQueue() override;

      TCallbackTimerQueue &operator=(
         const TCallbackTimerQueue &rhs) = delete;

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
      // We need to fully specify the IQueueTimers types to get around a bug in
      // doxygen 1.5.2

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

      TimerData *ValidateHandle(
         const Handle &handle) const;

      bool CancelTimer(
         TimerData *pData);

      ULONGLONG GetAbsoluteTimeout(
         TimerData &data,
         Milliseconds timeout) const;

      void InsertTimer(
         TimerData *pData,
         Milliseconds timeout);

      void InsertTimer(
         TimerData *pData,
         ULONGLONG absoluteTimeout);

      TimerQueue m_queue;

      const IProvideTickCount64 &m_tickProvider;

      TimerData *m_pTimeoutsToBeHandled;

      TimerData *m_pTimeoutsThatHaveBeenHandled;

      const Milliseconds m_maxTimeout;

      CAtomicBool m_shuttingDown;

      LockType m_lock;
};

typedef TCallbackTimerQueue<CCallbackTimerQueueDefaultTraits> CCallbackTimerQueue;

extern template class TCallbackTimerQueue<CCallbackTimerQueueDefaultTraits>;

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: CallbackTimerQueue.h
///////////////////////////////////////////////////////////////////////////////
