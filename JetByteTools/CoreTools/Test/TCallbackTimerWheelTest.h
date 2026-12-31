#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: TCallbackTimerWheelTest.h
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

#include "JetByteTools/CoreTools/Mock/TestCallbackTimerWheel.h"
#include "JetByteTools/CoreTools/Mock/MockTickCountProvider.h"

#include "JetByteTools/TestTools/TestException.h"
#include "JetByteTools/TestTools/RunTest.h"

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {
namespace Test {

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerWheelTest
///////////////////////////////////////////////////////////////////////////////

template <typename Q>
class TCallbackTimerWheelTest :
   public TCallbackTimerQueueTestBase<
      Mock::TTestCallbackTimerWheel<Q>,
      TCallbackTimerWheelTest<Q>,
      Mock::CMockTickCountProvider>
{
   public :

      typedef TCallbackTimerQueueTestBase<
         Mock::TTestCallbackTimerWheel<Q>,
         TCallbackTimerWheelTest<Q>,
         Mock::CMockTickCountProvider> Base;

      static void TestAll(
         JetByteTools::Test::CTestMonitor &monitor,
         const _tstring &className);

      static void TestSizes();
      static void TestConstruct();
      static void TestGetMaximumTimeout();
      static void TestGetNextTimeout();
      static void TestSetTimerWhenNowNotEqualToCurrent();
      static void TestSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrent();
      static void TestSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrentNoOtherTimersSet();
      static void TestOneShotTimerSetTimerWhenNowNotEqualToCurrent();
      static void TestOneShotTimerSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrent();
      static void TestOneShotTimerSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrentNoOtherTimersSet();
      static void TestGetNextTimeoutWhenWheelWraps();

      static void TestSetTimerFirstTimerNotChangedMultipleTimersAtSameSlot();
      static void TestSetTimerFirstTimerNotChangedSetWithinSameSlot();

      // Test traits...
      enum traits
      {
         timerGranularity = 15,
         maxTimeout = 4000,
         creationQueriesTicks = true,
         creationCreatesTimer = false,
         setQueriesTicks = true,
         failedSetQueriesTicks = true,
         handleTimeoutQueriesTicksPerTimer = false,
         timersAtSameTimeAreExpiredInOrderSet = false,
         supportsStateChangeOptimisation = true,
      };

      static constexpr bool beginTimeoutHandlesAllInOneCall = Q::Traits::beginTimeoutHandlesAllInOneCall;

      static constexpr bool handleValidationEnabled = Q::Traits::validateHandles;

      static constexpr bool monitoringEnabled = Q::Traits::monitor;

      static const _tstring shortName;
};

template<typename Q>
const _tstring TCallbackTimerWheelTest<Q>::shortName = _T("  W - ");

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestAll(
   JetByteTools::Test::CTestMonitor& monitor,
   const _tstring& className)
{
   Base::TestAll(monitor, className);

   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestSizes);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestConstruct);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestGetMaximumTimeout);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestGetNextTimeout);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestSetTimerWhenNowNotEqualToCurrent);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrent);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrentNoOtherTimersSet);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestOneShotTimerSetTimerWhenNowNotEqualToCurrent);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestOneShotTimerSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrent);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestOneShotTimerSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrentNoOtherTimersSet);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestGetNextTimeoutWhenWheelWraps);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestSetTimerFirstTimerNotChangedMultipleTimersAtSameSlot);
   RUN_TEMPLATE_TEST_EX_1(monitor, TCallbackTimerWheelTest, Q, className, TestSetTimerFirstTimerNotChangedSetWithinSameSlot);
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestSizes()
{
   // This test is designed to show that the Empty Base Optimisation is
   // working correctly and we do not pay for functionalit that we're not
   // using. Monitoring and handle validation are optional features that
   // are controlled by traits supplied when the type is defined. When
   // the functionality is present the objects are bigger.

   const size_t sizeOfBaseObject = 96;

   // The size of the lock used can vary based on Config.h defines
   const auto sizeOfLock = sizeof(typename Q::LockType);

   const auto sizeOfObject = sizeOfBaseObject + sizeOfLock;

   const auto sizeOfMonitor = sizeof(void *);

   // The size of the handle map used can change based on the
   // traits that are specified for the container used to track
   // the handles. This can vary based on Config.h defines...
   const auto sizeOfHandleMap = sizeof(typename Q::ActiveHandles);

   if constexpr (Q::Traits::monitor && Q::Traits::validateHandles)
   {
      THROW_IF_EQUAL_EX(0, sizeOfHandleMap);
      THROW_IF_NOT_EQUAL_EX(sizeof(Q), sizeOfObject + sizeOfMonitor + sizeOfHandleMap);
      THROW_IF_NOT_EQUAL_EX(sizeof(typename Q::TimerData), 104);
   }
   else if constexpr (Q::Traits::monitor)
   {
      THROW_IF_NOT_EQUAL_EX(1, sizeOfHandleMap);
      THROW_IF_NOT_EQUAL_EX(sizeof(Q), sizeOfObject + sizeOfMonitor);
      THROW_IF_NOT_EQUAL_EX(sizeof(typename Q::TimerData), 80);
   }
   else if constexpr (Q::Traits::validateHandles)
   {
      THROW_IF_EQUAL_EX(0, sizeOfHandleMap);
      THROW_IF_NOT_EQUAL_EX(sizeof(Q), sizeOfObject + sizeOfHandleMap);
      THROW_IF_NOT_EQUAL_EX(sizeof(typename Q::TimerData), 104);
   }
   else
   {
      THROW_IF_NOT_EQUAL_EX(1, sizeOfHandleMap);
      THROW_IF_NOT_EQUAL_EX(sizeof(Q), sizeOfObject);
      THROW_IF_NOT_EQUAL_EX(sizeof(typename Q::TimerData), 80);
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestConstruct()
{
   static const Milliseconds maximumTimeout = 4000;

   static const Milliseconds timerGranularity = 50;

   {
      Q CallbackTimerWheel(maximumTimeout);
   }

   Mock::CMockTimerQueueMonitor monitor;

   {
      Q CallbackTimerWheel(monitor, maximumTimeout);

      Base::CheckConstructionResults(monitor);
   }

   Base::CheckDestructionResults(monitor);

   {
      Q CallbackTimerWheel(maximumTimeout, timerGranularity);
   }

   {
      Q CallbackTimerWheel(monitor, maximumTimeout, timerGranularity);

      Base::CheckConstructionResults(monitor);
   }

   Base::CheckDestructionResults(monitor);

   Mock::CMockTickCountProvider tickProvider;

   {
      Q CallbackTimerWheel(maximumTimeout, tickProvider);

      Base::CheckConstructionResults(tickProvider);
   }

   {
      Q CallbackTimerWheel(monitor, maximumTimeout, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);
   }

   Base::CheckDestructionResults(monitor);

   {
      Q CallbackTimerWheel(maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(tickProvider);
   }

   {
      Q CallbackTimerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);
   }

   Base::CheckDestructionResults(monitor);
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestGetMaximumTimeout()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      Q CallbackTimerWheel(monitor, maximumTimeout, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(maximumTimeout == CallbackTimerWheel.GetMaximumTimeout());

      tickProvider.CheckNoResults();
   }

   Base::CheckDestructionResults(monitor);

   {
      static const Milliseconds maximumTimeout = 10;

      Q CallbackTimerWheel(monitor, maximumTimeout, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(maximumTimeout == CallbackTimerWheel.GetMaximumTimeout());

      tickProvider.CheckNoResults();
   }

   Base::CheckDestructionResults(monitor);

   THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestGetNextTimeout()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer1;

      IQueueTimers::Handle handle1 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer1, 20, 1);

      THROW_ON_FAILURE_EX(30 == timerWheel.GetNextTimeout());     // Timers actual expiry is rounded up to next granularity

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(1);

      THROW_ON_FAILURE_EX(29 == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(15);

      THROW_ON_FAILURE_EX(15 == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(16);

      THROW_ON_FAILURE_EX(14 == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(29);

      THROW_ON_FAILURE_EX(1 == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(30);

      THROW_ON_FAILURE_EX(0 == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      (void)handle1;
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      Base::CheckDestructionResults(monitor, _T("|OnTimerCreated|OnTimerSet|OnTimer|OnTimerDeleted|"));

      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
   else
   {
      Base::CheckDestructionResults(monitor, _T("|OnTimerCreated|OnTimerSet|OnTimer|"));
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestSetTimerWhenNowNotEqualToCurrent()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      Milliseconds now = 0;

      IQueueTimers::Handle handle1 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, timeout1, 1, now);

      Milliseconds expectedTimeout = Base::CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now = 200;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout = Base::CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now set another timer for the timeout, this should be set for now + timeout NOT 0 + timeout even
      // though the timer wheel thinks that the current time is 0.

      const Milliseconds timeout2 = 500;

      IQueueTimers::Handle handle2 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, timeout2, 2, now);

      expectedTimeout = Base::CalculateExpectedTimeout(timeout2, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      (void)handle1;
      (void)handle2;
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrent()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      Milliseconds now = 0;

      IQueueTimers::Handle handle1 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, timeout1, 1, now);

      Milliseconds expectedTimeout = Base::CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now = 2 * maximumTimeout;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout = Base::CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now try and set another timer. This will fail as the wheel is too far behind
      // real time...

      const Milliseconds timeout2 = 500;

      const IQueueTimers::Handle handle2 = timerWheel.CreateTimer();

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle2);

      THROW_ON_NO_EXCEPTION_EX_4(timerWheel.SetTimer, handle2, timer, timeout2, 2);

      Base::CheckTickProviderFailedSetTimerResults(tickProvider, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      (void)handle1;
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrentNoOtherTimersSet()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      const Milliseconds now = 2 * maximumTimeout;

      tickProvider.SetTickCount(now);

      // the wheel's 'current' is zero, now is more than the size of the wheel but since no
      // timers are set the wheel can be adjusted to 'now' before setting the timer

      IQueueTimers::Handle handle1 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, timeout1, 1, now);

      const Milliseconds expectedTimeout = Base::CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      (void)handle1;
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestOneShotTimerSetTimerWhenNowNotEqualToCurrent()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      timerWheel.SetTimer(timer, timeout1, 1);

      Base::CheckTickProviderSetTimerResults(tickProvider);

      Milliseconds expectedTimeout = Base::CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      const Milliseconds now = 200;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout = Base::CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now set another timer for the timeout, this should be set for now + timeout NOT 0 + timeout even
      // though the timer wheel thinks that the current time is 0.

      const Milliseconds timeout2 = 500;

      timerWheel.SetTimer(timer, timeout2, 2);

      Base::CheckTickProviderSetTimerResults(tickProvider, now);

      expectedTimeout = Base::CalculateExpectedTimeout(timeout2, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestOneShotTimerSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrent()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      timerWheel.SetTimer(timer, timeout1, 1);

      Base::CheckTickProviderSetTimerResults(tickProvider);

      Milliseconds expectedTimeout = Base::CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      const Milliseconds now = 2 * maximumTimeout;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout = Base::CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now try and set another timer. This will fail as the wheel is too far behind
      // real time...

      const Milliseconds timeout2 = 500;

      THROW_ON_NO_EXCEPTION_EX_3(timerWheel.SetTimer, timer, timeout2, 2);

      Base::CheckTickProviderFailedSetTimerResults(tickProvider, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestOneShotTimerSetTimerWhenNowMoreThanMaxTimeoutLargerThanCurrentNoOtherTimersSet()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      const Milliseconds now = 2 * maximumTimeout;

      tickProvider.SetTickCount(now);

      // the wheel's 'current' is zero, now is more than the size of the wheel but since no
      // timers are set the wheel can be adjusted to 'now' before setting the timer

      timerWheel.SetTimer(timer, timeout1, 1);

      Base::CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = Base::CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestGetNextTimeoutWhenWheelWraps()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      // First step the timer wheel to a point where we can wrap a timer...

      {
         Mock::CLoggingCallbackTimer timer;

         IQueueTimers::Handle handle = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, 3000, 1);

         THROW_ON_FAILURE_EX(3015 == timerWheel.GetNextTimeout());     // Timers actual expiry is rounded up to next granularity

         tickProvider.CheckResult(_T("|GetTickCount|"));

         tickProvider.SetTickCount(3015);

         Base::HandleTimeouts(timerWheel);

         tickProvider.CheckResult(_T("|GetTickCount|"));

         timer.CheckResult(_T("|OnTimer: 1|"));

         THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

         tickProvider.CheckNoResults();

         (void)handle;
      }

      // Now cause a wrap

      {
         Mock::CLoggingCallbackTimer timer;

         IQueueTimers::Handle handle = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, 1000, 2);

         THROW_ON_FAILURE_EX(1005 == timerWheel.GetNextTimeout());     // Timers actual expiry is rounded up to next granularity

         tickProvider.CheckResult(_T("|GetTickCount|"));

         tickProvider.SetTickCount(1005);

         Base::HandleTimeouts(timerWheel);

         tickProvider.CheckResult(_T("|GetTickCount|"));

         timer.CheckResult(_T("|OnTimer: 2|"));

         THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

         tickProvider.CheckNoResults();

         (void)handle;
      }
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestSetTimerFirstTimerNotChangedMultipleTimersAtSameSlot()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      Milliseconds now = 0;

      IQueueTimers::Handle handle1 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, timeout1, 1, now);

      Milliseconds expectedTimeout = Base::CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now = 200;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout = Base::CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now set another timer for the timeout, this should be set for now + timeout NOT 0 + timeout even
      // though the timer wheel thinks that the current time is 0.

      const Milliseconds timeout2 = 500;

      IQueueTimers::Handle handle2 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, timeout2, 2, now);

      expectedTimeout = Base::CalculateExpectedTimeout(timeout2, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now the test..

      // set timer 1 again, to the same place in the wheel that timer 2 is set at and the first timer has
      // not changed... (due to granularity)

      bool firstToExpireHasChanged = false;

      timerWheel.SetTimer(handle1, timer, timeout2 - 10, 1, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged);

      THROW_IF_NOT_EQUAL_EX(firstToExpireHasChanged, false);

      expectedTimeout = Base::CalculateExpectedTimeout(timeout2 - 10, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      (void)handle2;
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template<typename Q>
void TCallbackTimerWheelTest<Q>::TestSetTimerFirstTimerNotChangedSetWithinSameSlot()
{
   Mock::CMockTickCountProvider tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      static const Milliseconds maximumTimeout = 4000;

      static const Milliseconds timerGranularity = 15;

      Q timerWheel(monitor, maximumTimeout, timerGranularity, tickProvider);

      Base::CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerWheel.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      Milliseconds now = 0;

      IQueueTimers::Handle handle1 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, timeout1, 1, now);

      Milliseconds expectedTimeout = Base::CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now = 200;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout = Base::CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now set another timer for the timeout, this should be set for now + timeout NOT 0 + timeout even
      // though the timer wheel thinks that the current time is 0.

      const Milliseconds timeout2 = 500;

      IQueueTimers::Handle handle2 = Base::CreateAndSetTimer(tickProvider, timerWheel, timer, timeout2, 2, now);

      expectedTimeout = Base::CalculateExpectedTimeout(timeout2, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now the test..

      // set timer 2 again, to the same place in the wheel that timer 2 is set at and the first timer has
      // not changed... (due to granularity)

      bool firstToExpireHasChanged = false;

      timerWheel.SetTimer(handle2, timer, timeout2 - 10, 1, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged);

      THROW_IF_NOT_EQUAL_EX(firstToExpireHasChanged, false);

      expectedTimeout = Base::CalculateExpectedTimeout(timeout2 - 10, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerWheel.GetNextTimeout());

      (void)handle1;
   }

   if (handleValidationEnabled && Q::Traits::monitor)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Test
} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: TCallbackTimerWheelTest.h
///////////////////////////////////////////////////////////////////////////////
