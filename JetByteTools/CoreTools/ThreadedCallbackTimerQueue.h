#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: ThreadedCallbackTimerQueue.h
///////////////////////////////////////////////////////////////////////////////
//
// The code in this file is released under the The MIT License (MIT)
//
// Copyright (c) 2004 JetByte Limited.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the “Software”), to deal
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

#include "Types.h"
#include "IHandleTimerQueueTimeouts.h"
#include "IProvideTickCount64.h"
#include "Thread.h"
#include "IRunnable.h"
#include "AutoResetEvent.h"
#include "ManualResetEvent.h"
#include "LockableObject.h"
#include "ConditionalSmartPointer.h"

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {

///////////////////////////////////////////////////////////////////////////////
// Classes defined in other files...
///////////////////////////////////////////////////////////////////////////////

class ISupportTimerQueueFacade;
class IMonitorThreadedCallbackTimerQueue;

///////////////////////////////////////////////////////////////////////////////
// CThreadedCallbackTimerQueue
///////////////////////////////////////////////////////////////////////////////

/// A class that manages a group of timers that implement IQueueTimers::Timer
/// and which have their IQueueTimers::Timer::OnTimer() method called when the
/// timer expires. The class uses an implementation of IManageTimerQueue to manage
/// the timers and then manages its own timeouts using a thread to call
/// IManageTimerQueue::BeginTimeoutHandling() every GetNextTimeout() milliseconds.
/// You can configure it to use CCallbackTimerQueue or
/// supply your own implementation of IManageTimerQueue.
/// See <a href="http://www.lenholgate.com/archives/000381.html">here</a> for
/// more details.
///
/// \note Threading model: This class IS thread-safe and is the recommended public
/// interface for multi-threaded applications. It serializes every call into the
/// underlying timer-queue implementation with an internal lock and drives timeout
/// handling on a dedicated background thread. The implementation is any
/// ISupportTimerQueueFacade - by default CCallbackTimerQueue (red-black-tree
/// based), but TCallbackTimerWheel (timer-wheel based) or a user-supplied
/// implementation can be plugged in instead. Use this class — rather than either
/// core directly - whenever timers may be touched from more than one thread.
///
/// \note Design: This facade implements the smaller IHandleTimerQueueTimeouts
/// interface, NOT ISupportTimerQueueFacade. It deliberately does not expose
/// GetNextTimeout/HandleTimeouts publicly, because it drives the inner core
/// internally. This is intentional interface segregation, not an omission.
///
/// \ingroup Timers
/// \ingroup Threading

class CThreadedCallbackTimerQueue :
   public IHandleTimerQueueTimeouts,
   private IRunnable
{
   public :

      /// Create a timer queue.

      CThreadedCallbackTimerQueue();

      /// Create a timer queue and monitor it with the supplied monitor.

      explicit CThreadedCallbackTimerQueue(
         IMonitorThreadedCallbackTimerQueue &monitor);

      /// Create a timer queue that uses the provided instance of IProvideTickCount64 to
      /// obtain its tick counts rather than getting them directly from the system.

      explicit CThreadedCallbackTimerQueue(
         const IProvideTickCount64 &tickProvider);

      /// Create a timer queue that uses the provided instance of IProvideTickCount64 to
      /// obtain its tick counts rather than getting them directly from the system.
      /// Monitor it with the supplied monitor.

      CThreadedCallbackTimerQueue(
         IMonitorThreadedCallbackTimerQueue &monitor,
         const IProvideTickCount64 &tickProvider);

      /// Create a timer queue that uses the supplied instance of IHandleTimerQueueTimeouts as its
      /// implementation. Note that we don't take ownership of the implementation, it's up
      /// to you to manage its lifetime.

      explicit CThreadedCallbackTimerQueue(
         ISupportTimerQueueFacade &impl);

      /// Create a timer queue that uses the supplied instance of IHandleTimerQueueTimeouts as its
      /// implementation. Note that we don't take ownership of the implementation, it's up
      /// to you to manage its lifetime. Monitor it with the supplied monitor.

      CThreadedCallbackTimerQueue(
         ISupportTimerQueueFacade &impl,
         IMonitorThreadedCallbackTimerQueue &monitor);

      CThreadedCallbackTimerQueue(
         const CThreadedCallbackTimerQueue &rhs) = delete;

      ~CThreadedCallbackTimerQueue() override;

      CThreadedCallbackTimerQueue &operator=(
         const CThreadedCallbackTimerQueue &rhs) = delete;

      /// Sets the name of the timer queue thread as displayed in the Visual Studio debugger
      /// to the supplied name. By default the constructors set the name of the thread
      /// to "TimerQueue".

      void SetThreadName(
         const _tstring &threadName) const;

      /// Starts the shutdown process and returns immediately.

      void BeginShutdown() override;

      /// Initiates a shutdown (if one isn't already in progress) and then waits
      /// for it to complete. Does not return until the shutdown has completed or
      /// the timeout has expired. Returns true if the shutdown is complete.

      bool WaitForShutdownToComplete(
         Milliseconds timeout = INFINITE) override;

      void DumpStats(
         const JetByteTools::Core::_tstring &message) const;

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
         UpdateTimerIf updateIf,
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

      /// Called when the timer queue thread is terminated due to an exception
      /// this is a BAD situation! Override this to deal with it, log the error,
      /// etc...

      virtual void OnThreadTerminationException(
         const _tstring &message);

      /// Called on the timer thread when the timer thread is started

      virtual bool OnThreadInitialised();

      /// Called on the timer thread when the thread is shutting down

      virtual void OnThreadShutdown();

   private :

      Milliseconds GetNextTimeout();

      bool BeginTimeoutHandling() override;

      void EndTimeoutHandling() override;

      void SignalStateChange();

      // Implement IRunnable

      unsigned int Run() override;

      IMonitorThreadedCallbackTimerQueue &m_monitor;

      mutable CLockableObject m_lock;

      CManualResetEvent m_shutdownEvent;

      CAutoResetEvent m_stateChangeEvent;

      CThread m_thread;

      TConditionalSmartPointer<ISupportTimerQueueFacade> m_spTimerQueue;

      #if (JETBYTE_PERF_TIMER_COLLECT_STATS == 1)
      struct Stats
      {
         size_t timeoutsProcessed = 0;
         size_t stateChanges = 0;
         size_t totalTimersProcessed = 0;
         size_t maxTimersProcessed = 0;
         size_t totalProcessingLoops = 0;
         size_t maxLoopIterations = 0;

         size_t createTimer = 0;
         size_t timerIsSet = 0;
         size_t setTimer1 = 0;
         size_t setTimer2= 0;
         size_t setTimer3 = 0;
         size_t setTimer4 = 0;
         size_t updateTimer1= 0;
         size_t updateTimer2 = 0;
         size_t cancelTimer1 = 0;
         size_t cancelTimer2 = 0;
         size_t destroyTimer1 = 0;
         size_t destroyTimer2 = 0;
      };

      mutable Stats m_stats;
      #endif
};

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: ThreadedCallbackTimerQueue.h
///////////////////////////////////////////////////////////////////////////////
