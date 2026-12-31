#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: TCallbackTimerQueueTest.h
///////////////////////////////////////////////////////////////////////////////
//
// The code in this file is released under the The MIT License (MIT)
//
// Copyright (c) 2026 JetByte Limited.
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

#include "CallbackTimerQueueTestBase.h"

#include "JetByteTools/CoreTools/CallbackTimerQueue.h"
#include "JetByteTools/CoreTools/ToString.h"

#include "JetByteTools/CoreTools/Mock/MockTickCount64Provider.h"

#include "JetByteTools/TestTools/TestException.h"
#include "JetByteTools/TestTools/RunTest.h"

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {
namespace Test {

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerQueueTest
///////////////////////////////////////////////////////////////////////////////

template <typename Q>
class TCallbackTimerQueueTest :
   public TCallbackTimerQueueTestBase<
      Q,
      TCallbackTimerQueueTest<Q>,
      Mock::CMockTickCount64Provider>
{
   public :

      typedef TCallbackTimerQueueTestBase<
         Q,
         TCallbackTimerQueueTest<Q>,
         Mock::CMockTickCount64Provider> Base;

      static void TestAll(
         JetByteTools::Test::CTestMonitor &monitor,
         const _tstring &className);

      static void TestSizes();
      static void TestGetMaxTimeout();
      static void TestSetTimerPastTickCount64CountWrap();

      // Test traits...
      enum traits
      {
         timerGranularity = 1,
         maxTimeout = 4294967294,
         creationQueriesTicks = false,
         creationCreatesTimer = false,
         setQueriesTicks = true,
         failedSetQueriesTicks = false,
         handleTimeoutQueriesTicksPerTimer = true,
         timersAtSameTimeAreExpiredInOrderSet = true,
         supportsStateChangeOptimisation = true,
      };

      static constexpr bool beginTimeoutHandlesAllInOneCall = false;

      static constexpr bool handleValidationEnabled = Q::Traits::validateHandles;

      static constexpr bool monitoringEnabled = Q::Traits::monitor;

      static const _tstring shortName;
};

template<typename Q>
const _tstring TCallbackTimerQueueTest<Q>::shortName = _T("QEx - ");

template<typename Q>
void TCallbackTimerQueueTest<Q>::TestAll(
   JetByteTools::Test::CTestMonitor& monitor,
   const _tstring& className)
{
   Base::TestAll(monitor, className);

   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerQueueTest, Q, className, TestSizes);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerQueueTest, Q, className, TestGetMaxTimeout);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerQueueTest, Q, className, TestSetTimerPastTickCount64CountWrap);
}

template<typename Q>
void TCallbackTimerQueueTest<Q>::TestSizes()
{
   // This test is designed to show that the Empty Base Optimisation is
   // working correctly and we do not pay for functionalit that we're not
   // using. Monitoring and handle validation are optional features that
   // are controlled by traits supplied when the type is defined. When
   // the functionality is present the objects are bigger.

   const size_t sizeOfBaseObject = 40;

   // The size of the lock used can vary based on Config.h defines
   const auto sizeOfLock = sizeof(typename Q::LockType);

   // The size of the timer queue used can change based on the
   // traits that are specified for the container used. This can
   // vary based on Config.h defines...
   const auto sizeOfQueue = sizeof(typename Q::TimerQueue);

   const auto sizeOfObject = sizeOfBaseObject + sizeOfLock + sizeOfQueue;

   // The size of the handle map used can change based on the
   // traits that are specified for the container used to track
   // the handles. This can vary based on Config.h defines...
   const auto sizeOfHandleMap = sizeof(typename Q::ActiveHandles);

   const auto sizeOfMonitor = sizeof(void *);

   if constexpr (Q::Traits::monitor && Q::Traits::validateHandles)
   {
      THROW_IF_EQUAL_EX(0, sizeOfHandleMap);
      THROW_IF_EQUAL_EX(0, sizeOfQueue);
      THROW_IF_NOT_EQUAL_EX(sizeof(Q), sizeOfObject + sizeOfMonitor + sizeOfHandleMap);
      THROW_IF_NOT_EQUAL_EX(sizeof(typename Q::TimerData), 128);
   }
   else if constexpr (Q::Traits::monitor)
   {
      THROW_IF_NOT_EQUAL_EX(1, sizeOfHandleMap);
      THROW_IF_EQUAL_EX(0, sizeOfQueue);
      THROW_IF_NOT_EQUAL_EX(sizeof(Q), sizeOfObject + sizeOfMonitor);
      THROW_IF_NOT_EQUAL_EX(sizeof(typename Q::TimerData), 104);
   }
   else if constexpr (Q::Traits::validateHandles)
   {
      THROW_IF_EQUAL_EX(0, sizeOfHandleMap);
      THROW_IF_EQUAL_EX(0, sizeOfQueue);
      THROW_IF_NOT_EQUAL_EX(sizeof(Q), sizeOfObject + sizeOfHandleMap);
      THROW_IF_NOT_EQUAL_EX(sizeof(typename Q::TimerData), 128);
   }
   else
   {
      THROW_IF_NOT_EQUAL_EX(1, sizeOfHandleMap);
      THROW_IF_EQUAL_EX(0, sizeOfQueue);
      THROW_IF_NOT_EQUAL_EX(sizeof(Q), sizeOfObject);
      THROW_IF_NOT_EQUAL_EX(sizeof(typename Q::TimerData), 104);
   }
}

template<typename Q>
void TCallbackTimerQueueTest<Q>::TestGetMaxTimeout()
{
   Mock::CMockTimerQueueMonitor monitor;

   Mock::CMockTickCount64Provider tickProvider;

   {
      const Q timerQueue(monitor, tickProvider);

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(4294967294U == timerQueue.GetMaximumTimeout());

      tickProvider.CheckNoResults();

      // GetMaximumTimeout() doesn't reduce the value that it returns as the 64bit
      // rollover approaches; which means you WILL get an exception if you try and
      // set a timer that is less than the value returned by GetMaximumTimeout()
      // but which crosses the rollover point. I'll fix this if I get enough
      // repeatable bug reports.

      const ULONGLONG rollOver = 0;
      const ULONGLONG beforeRollOver = rollOver - 1000;

      tickProvider.SetTickCount(beforeRollOver);

      THROW_ON_FAILURE_EX(4294967294U == timerQueue.GetMaximumTimeout());

      tickProvider.CheckNoResults();
   }

   THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
}

template<typename Q>
void TCallbackTimerQueueTest<Q>::TestSetTimerPastTickCount64CountWrap()
{
   Mock::CMockTimerQueueMonitor monitor;

   const ULONGLONG rollOver = 0;
   const ULONGLONG beforeRollOver = rollOver - 1000;

   Mock::CMockTickCount64Provider tickProvider(beforeRollOver);

   {
      Mock::CLoggingCallbackTimer timer;

      Q timerQueue(monitor, tickProvider);

      const _tstring resultBeforeRollOver = _T("|GetTickCount: ") + ToString(beforeRollOver) + _T("|");

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle);

      // Set a single timer for 100ms after the tick count rolls to 0.

      THROW_ON_NO_EXCEPTION_EX_4(timerQueue.SetTimer, handle, timer, 1100, 1);

      tickProvider.CheckResult(resultBeforeRollOver);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.CancelTimer(handle));

      // Set a single timer for 1ms before the tick count rolls to 0.

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, 999, 1));

      tickProvider.CheckResult(resultBeforeRollOver);

      THROW_ON_FAILURE_EX(999 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(resultBeforeRollOver);

      // Set the time to the point where the tick count rolls over.

      tickProvider.SetTickCount(rollOver);

      // The timer expired 1ms ago...

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      // Check that the time goes off.

      CCallbackTimerQueueTestBase::HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      timer.CheckResult(_T("|OnTimer: 1|"));

      // Prove that once we HAVE wrapped then all is well again for another zillion years...

      // Set a single timer for 1000ms time.

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, 1000, 1));

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      THROW_ON_FAILURE_EX(1000 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      // Set the tick count to the timeout time.

      tickProvider.SetTickCount(1000);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 1000|"));

      // Check that the timer goes off.

      CCallbackTimerQueueTestBase::HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: 1000|"));

      timer.CheckResult(_T("|OnTimer: 1|"));

      // Check that there are no more timers to go off.

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
}

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Test
} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: TCallbackTimerQueueTest.h
///////////////////////////////////////////////////////////////////////////////