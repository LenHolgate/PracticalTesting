#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: TCallbackTimerQueueTestBase.h
///////////////////////////////////////////////////////////////////////////////
//
// The code in this file is released under the The MIT License (MIT)
//
// Copyright (c) 2010 JetByte Limited.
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

#include "JetByteTools/CoreTools/Mock/LoggingCallbackTimer.h"
#include "JetByteTools/CoreTools/Mock/MockTimerQueueMonitor.h"
#include "JetByteTools/CoreTools/Mock/MockTickCount64Provider.h"
#include "JetByteTools/CoreTools/Mock/TestTimerQueueFacade.h"

#include "JetByteTools/CoreTools/DebugTrace.h"
#include "JetByteTools/CoreTools/ISupportTimerQueueFacade.h"
#include "JetByteTools/CoreTools/PerformanceCounter.h"

#include "JetByteTools/TestTools/RunTest.h"

///////////////////////////////////////////////////////////////////////////////
// Defines - make sure they're set even if the user doesn't set them.
///////////////////////////////////////////////////////////////////////////////

#ifndef JETBYTE_TEST_SHOW_INDIVIDUAL_TIMES
#define JETBYTE_TEST_SHOW_INDIVIDUAL_TIMES 0
#endif

#ifndef JETBYTE_TEST_SHOW_NUM_TIMER_EVENTS
#define JETBYTE_TEST_SHOW_NUM_TIMER_EVENTS 0
#endif

#ifndef JETBYTE_PERF_NUM_TEST_RUNS
#define JETBYTE_PERF_NUM_TEST_RUNS 10
#endif

///////////////////////////////////////////////////////////////////////////////
// Classes defined in other files...
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools
{
   namespace Test
   {
      class CTestMonitor;
   }
}

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {
namespace Test {

///////////////////////////////////////////////////////////////////////////////
// CCallbackTimerQueueTestBase
///////////////////////////////////////////////////////////////////////////////

class CCallbackTimerQueueTestBase
{
   public :

      static void HandleTimeouts(
         ISupportTimerQueueFacade &timerQueue,
         const bool handleAll = false)
      {
         while (timerQueue.BeginTimeoutHandling())
         {
            timerQueue.HandleTimeouts();

            timerQueue.EndTimeoutHandling();

            if (!handleAll)
            {
               break;
            }
         }
      }
};

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerQueueTestBase
///////////////////////////////////////////////////////////////////////////////

template <class TimerQueue, class QueueTraits, class TickProvider>
class TCallbackTimerQueueTestBase : protected CCallbackTimerQueueTestBase
{
   public :

      typedef TCallbackTimerQueueTestBase<TimerQueue, QueueTraits, TickProvider> Base;

      static void TestConstruct();
      static void TestCreateTimer();
      static void TestDestroyTimer();
      static void TestGetNextTimeoutNoTimersSet();
      static void TestHandleTimeoutsNoTimersSetNoTimePassed();
      static void TestHandleTimeoutsNoTimersSet();
      static void TestSetTimer();
      static void TestSetTimerWithMaxTimeout();
      static void TestTimerIsSetWhenTimerIsSet();
      static void TestTimerIsSetWhenTimerIsNotSet();
      static void TestTimerIsSetDuringTimeoutHandling();
      static void TestGetNextTimeoutWithTimerSet();
      static void TestSetTimerIfSetTimerAlwaysTimerIsNotSet();
      static void TestSetTimerIfSetTimerAlwaysTimerIsAlreadySet();
      static void TestSetTimerIfSetTimerIfNotSetTimerIsNotSet();
      static void TestSetTimerIfSetTimerIfNotSetTimerIsAlreadySet();
      static void TestCancelTimerNotSet();
      static void TestCancelTimerInvalidHandle();
      static void TestCancelTimer();
      static void TestCancelTimerFirstToExpire();
      static void TestCancelTimerNotFirstToExpire();
      static void TestUpdateTimer();
      static void TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndNewTimeIsSooner();
      static void TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndNewTimeIsNotSooner();
      static void TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndTimerIsNotSet();
      static void TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndNewTimeIsLater();
      static void TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndNewTimeIsNotLater();
      static void TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndTimerIsNotSet();
      static void TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndNewTimeIsSooner();
      static void TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndNewTimeIsLater();
      static void TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndTimerIsNotSet();
      static void TestTimer();
      static void TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandling();
      static void TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingTicksFasterThanGranularity();
      static void TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingTicksFasterThanGranularityMultipleTimers();
      static void TestBeginTimeoutHandlingEndTimeoutHandling();
      static void TestMultipleCallsToBeginTimeoutHandlingWithoutEndTimeoutHandling();
      static void TestMultipleCallsToEndTimeoutHandling();
      static void TestMultipleCallsToHandleTimeout();
      static void TestBeginTimeoutHandlingSetTimerSameTimerNow();
      static void TestBeginTimeoutHandlingSetTimerSameTimerLater();
      static void TestBeginTimeoutHandlingSetTimerNewTimerNow();
      static void TestBeginTimeoutHandlingSetTimerNewTimerLater();
      static void TestBeginTimeoutHandlingCancelTimer();
      static void TestBeginTimeoutHandlingDestroyTimer();
      static void TestHandleTimeoutSetTimer();
      static void TestHandleTimeoutSetTimerInOnTimer();
      static void TestHandleTimeoutSetTimerTwiceInOnTimer();
      static void TestHandleTimeoutCancelTimer();
      static void TestHandleTimeoutDestroyTimer();
      static void TestMultipleTimers();
      static void TestCancelExpiredTimer();
      static void TestGetMaxTimeout();
      static void TestMaxTimeout();
      static void TestResetTimer();
      static void TestOneShotTimer();
      static void TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingOneShotTimer();
      static void TestActiveTimersAtDestructionTime();
      static void TestMonitoring();
      static void TestCancelOneOfManyTimersAndThenHandleTimeouts();
      static void TestCancelOneOfManyTimersAndThenBeginTimeoutHandling();

      static void TestDestroyTimerDuringOnTimerInHandleTimeouts();

      static void TestSetTimerFirstTimerChanged();
      static void TestSetTimerFirstTimerNotChanged();

      static void TestCancelTimerFirstTimerChanged();

      static void TestShutdown();
      static void TestShutdownWithTimerSet();
      static void TestSetTimerAfterBeginShutdown();
      static void TestOneShotSetTimerAfterBeginShutdown();
      static void TestUpdateTimerAfterBeginShutdown();
      static void TestCancelTimerAfterBeginShutdown();

      static void TestBeginShutdownAfterBeginTimeoutHandling();
      static void TestBeginShutdownAfterBeginTimeoutHandlingWithTimerSet();
      static void TestBeginShutdownAfterBeginTimeoutHandlingSetTimerIsTimingOut();
      static void TestBeginShutdownAfterBeginTimeoutHandlingSetTimerIsTimingOutNewTimerAddedAfterBeginTimeoutHandling();
      static void TestBeginShutdownAfterBeginTimeoutHandlingMultipleTimers();
      static void TestShutdownOccursInDestructor();

      static void PerfTestCreateTimer();
      static void PerfTestSetTimer();
      static void PerfTestSetDifferentTimers();
      static void PerfTestSetDifferentTimersSameTimes();
      static void PerfTestHandleTimeouts();
      static void PerfTestBeginTimeoutHandling();

   protected :

      static void TestAll(
         JetByteTools::Test::CTestMonitor &monitor,
         const _tstring &className);

      static IQueueTimers::Handle CreateAndSetTimer(
         TickProvider &tickProvider,
         IQueueTimers &timerQueue,
         IQueueTimers::Timer &timer,
         Milliseconds timeout,
         IQueueTimers::UserData userData,
         Milliseconds expectedTickCount = 0);

      static void CheckConstructionResults(
         TickProvider &tickProvider,
         Milliseconds expectedTickCount = 0);

      static void CheckTickProviderResults(
         bool callQueriesTickCount,
         TickProvider  &tickProvider,
         Milliseconds expectedTickCount);

      static void CheckConstructionResults(
         Mock::CMockTimerQueueMonitor &monitor,
         TickProvider &tickProvider,
         Milliseconds expectedTickCount = 0);

      static void CheckConstructionResults(
         Mock::CMockTimerQueueMonitor &monitor);

      static void CheckDestructionResults(
         Mock::CMockTimerQueueMonitor &monitor,
         const _tstring &additional = _T("|"));

      static void CheckTickProviderSetTimerResults(
         TickProvider &tickProvider,
         Milliseconds expectedTickCount = 0);

      static void CheckTickProviderFailedSetTimerResults(
         TickProvider &tickProvider,
         Milliseconds expectedTickCount = 0);

      static void CheckTickProviderHandleTimeoutsResults(
         size_t numDifferentTimes,
         TickProvider &tickProvider,
         Milliseconds expectedTickCount = 0,
         bool moreTimersSet = true);

      static Milliseconds CalculateExpectedTimeout(
         Milliseconds timeout,
         Milliseconds now = 0,
         Milliseconds timerSetTime = 0);
};

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestAll(
   JetByteTools::Test::CTestMonitor &monitor,
   const _tstring &className)
{
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestConstruct);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCreateTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestDestroyTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestGetNextTimeoutNoTimersSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestHandleTimeoutsNoTimersSetNoTimePassed);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestHandleTimeoutsNoTimersSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimerWithMaxTimeout);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestTimerIsSetWhenTimerIsSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestTimerIsSetWhenTimerIsNotSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestTimerIsSetDuringTimeoutHandling);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestGetNextTimeoutWithTimerSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimerIfSetTimerAlwaysTimerIsNotSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimerIfSetTimerAlwaysTimerIsAlreadySet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimerIfSetTimerIfNotSetTimerIsNotSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimerIfSetTimerIfNotSetTimerIsAlreadySet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelTimerNotSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelTimerInvalidHandle);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelTimerFirstToExpire);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelTimerNotFirstToExpire);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndNewTimeIsSooner);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndNewTimeIsNotSooner);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndTimerIsNotSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndNewTimeIsLater);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndNewTimeIsNotLater);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndTimerIsNotSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndNewTimeIsSooner);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndNewTimeIsLater);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndTimerIsNotSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandling);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingTicksFasterThanGranularity);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingTicksFasterThanGranularityMultipleTimers);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingEndTimeoutHandling);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestMultipleCallsToBeginTimeoutHandlingWithoutEndTimeoutHandling);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestMultipleCallsToEndTimeoutHandling);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestMultipleCallsToHandleTimeout);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingSetTimerSameTimerNow);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingSetTimerSameTimerLater);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingSetTimerNewTimerNow);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingSetTimerNewTimerLater);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingCancelTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingDestroyTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestHandleTimeoutSetTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestHandleTimeoutSetTimerInOnTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestHandleTimeoutSetTimerTwiceInOnTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestHandleTimeoutCancelTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestHandleTimeoutDestroyTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelExpiredTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestResetTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestGetMaxTimeout);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestMaxTimeout);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestMultipleTimers);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestOneShotTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingOneShotTimer);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestActiveTimersAtDestructionTime);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestMonitoring);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelOneOfManyTimersAndThenHandleTimeouts);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelOneOfManyTimersAndThenBeginTimeoutHandling);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestDestroyTimerDuringOnTimerInHandleTimeouts);

   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimerFirstTimerChanged);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimerFirstTimerNotChanged);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelTimerFirstTimerChanged);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestShutdown);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestShutdownWithTimerSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestSetTimerAfterBeginShutdown);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestOneShotSetTimerAfterBeginShutdown);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestUpdateTimerAfterBeginShutdown);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestCancelTimerAfterBeginShutdown);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginShutdownAfterBeginTimeoutHandling);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginShutdownAfterBeginTimeoutHandlingWithTimerSet);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginShutdownAfterBeginTimeoutHandlingSetTimerIsTimingOut);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginShutdownAfterBeginTimeoutHandlingSetTimerIsTimingOutNewTimerAddedAfterBeginTimeoutHandling);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestBeginShutdownAfterBeginTimeoutHandlingMultipleTimers);
   RUN_TEMPLATE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, TestShutdownOccursInDestructor);

   const Milliseconds timeout = INFINITE;    // Don't time out the perf tests

   RUN_TIMED_TEMPLATE_PERFORMANCE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, PerfTestCreateTimer, timeout);
   RUN_TIMED_TEMPLATE_PERFORMANCE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, PerfTestSetTimer, timeout);
   RUN_TIMED_TEMPLATE_PERFORMANCE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, PerfTestSetDifferentTimers, timeout);
   RUN_TIMED_TEMPLATE_PERFORMANCE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, PerfTestSetDifferentTimersSameTimes, timeout);
   RUN_TIMED_TEMPLATE_PERFORMANCE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, PerfTestHandleTimeouts, timeout);
   RUN_TIMED_TEMPLATE_PERFORMANCE_TEST_EX_3(monitor, TCallbackTimerQueueTestBase, Q, T, P, className, PerfTestBeginTimeoutHandling, timeout);
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestConstruct()
{
   {
      Q timerQueue;
   }

   P tickProvider;

   {
      Q timerQueue(tickProvider);

      CheckConstructionResults(tickProvider);
   }

   Mock::CMockTimerQueueMonitor monitor;

   {
      Q timerQueue(monitor);

      CheckConstructionResults(monitor);
   }

   CheckDestructionResults(monitor);

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);
   }

   CheckDestructionResults(monitor);

}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCreateTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      const IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle);
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestDestroyTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle);

      const IQueueTimers::Handle handleCopy = T::handleValidationEnabled ? handle : 0;

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue == handle);

      tickProvider.CheckNoResults();

      if (T::handleValidationEnabled)
      {
         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.DestroyTimer, handleCopy);

         tickProvider.CheckNoResults();

         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.DestroyTimer, IQueueTimers::InvalidHandleValue);

         tickProvider.CheckNoResults();
      }
   }

   THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestGetNextTimeoutNoTimersSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();
   }

   THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestHandleTimeoutsNoTimersSetNoTimePassed()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      HandleTimeouts(timerQueue);

      CheckTickProviderHandleTimeoutsResults(0, tickProvider);
   }

   THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestHandleTimeoutsNoTimersSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      const Milliseconds now = 100;

      tickProvider.SetTickCount(now);

      HandleTimeouts(timerQueue);

      CheckTickProviderHandleTimeoutsResults(0, tickProvider, now);
   }

   THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      bool firstToExpireHasChanged = false;

      const Milliseconds timeout = 1000;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds nextTimeoutAtQueueGranularity = T::timerGranularity == 1 ? timeout : ((timeout / T::timerGranularity) + 1) * T::timerGranularity;

      THROW_IF_NOT_EQUAL_EX(timerQueue.GetNextTimeout(), nextTimeoutAtQueueGranularity);
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimerWithMaxTimeout()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      bool firstToExpireHasChanged = false;

      const Milliseconds timeout =  timerQueue.GetMaximumTimeout();

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds nextTimeoutAtQueueGranularity = T::timerGranularity == 1 ? timeout : ((timeout / T::timerGranularity) + 1) * T::timerGranularity;

      THROW_IF_NOT_EQUAL_EX(timerQueue.GetNextTimeout(), nextTimeoutAtQueueGranularity);
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestTimerIsSetWhenTimerIsSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, 1000, userData));

      CheckTickProviderSetTimerResults(tickProvider);

      THROW_ON_FAILURE_EX(true == timerQueue.TimerIsSet(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestTimerIsSetWhenTimerIsNotSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.TimerIsSet(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestTimerIsSetDuringTimeoutHandling()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      THROW_ON_FAILURE_EX(true == timerQueue.TimerIsSet(handle));

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      // The timer has now logically timed out, even though the callback hasn't been called yet, it will be called.
      // We can set the timer again here without any issue due to the way we allow timers to be set during expiry,
      // see TestBeginTimeoutHandlingSetTimer() 

      THROW_ON_FAILURE_EX(false == timerQueue.TimerIsSet(handle));

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      THROW_ON_FAILURE_EX(false == timerQueue.TimerIsSet(handle));

   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}


template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestGetNextTimeoutWithTimerSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, /*timerGranularity, */tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(1);

      THROW_ON_FAILURE_EX(expectedTimeout - 1 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(20);

      THROW_ON_FAILURE_EX(expectedTimeout - 20 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(2000);

      THROW_ON_FAILURE_EX(2000 > expectedTimeout);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimerIfSetTimerAlwaysTimerIsNotSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle);

      const Milliseconds newTimeout = 1200;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, newTimeout, userData, IQueueTimers::SetTimerIf::SetTimerAlways));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimerIfSetTimerAlwaysTimerIsAlreadySet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds newTimeout = 1200;

      THROW_ON_FAILURE_EX(true == timerQueue.SetTimer(handle, timer, newTimeout, userData, IQueueTimers::SetTimerIf::SetTimerAlways));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimerIfSetTimerIfNotSetTimerIsNotSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle);

      const Milliseconds newTimeout = 1200;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, newTimeout, userData, IQueueTimers::SetTimerIf::SetTimerIfNotSet));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimerIfSetTimerIfNotSetTimerIsAlreadySet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds newTimeoutNotUsed = 1200;

      THROW_ON_FAILURE_EX(true == timerQueue.SetTimer(handle, timer, newTimeoutNotUsed, userData, IQueueTimers::SetTimerIf::SetTimerIfNotSet));

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelTimerNotSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(false == timerQueue.CancelTimer(handle, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelTimerInvalidHandle()
{
   if (T::handleValidationEnabled)
   {
      Mock::CMockTimerQueueMonitor monitor;

      P tickProvider;

      {
         Q timerQueue(monitor, tickProvider);

         CheckConstructionResults(tickProvider);

         IQueueTimers::Handle handle = IQueueTimers::InvalidHandleValue;

         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.CancelTimer, handle);

         tickProvider.CheckNoResults();

         handle = 1;    // any old value

         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.CancelTimer, handle);

         tickProvider.CheckNoResults();
      }

      if (T::handleValidationEnabled && T::monitoringEnabled)
      {
         THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
      }
   }
   else
   {
      SKIP_TEST_EX(_T("TestCancelTimerInvalidHandle - only availble when handle validation is enabled"));
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, 1000, userData);

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(true == timerQueue.CancelTimer(handle, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

      timer.CheckNoResults();

      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelTimerFirstToExpire()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, 1000, userData);

      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer, 1200, userData);

      (void)handle2;

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(true == timerQueue.CancelTimer(handle1, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

      timer.CheckNoResults();

      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelTimerNotFirstToExpire()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, 1000, userData);

      (void)handle1;

      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer, 1200, userData);

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(true == timerQueue.CancelTimer(handle2, &firstToExpireHasChanged));

      if (T::supportsStateChangeOptimisation)
      {
         THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);
      }
      else
      {
         THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);
      }

      timer.CheckNoResults();

      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData));

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds newTimeout = 1200;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(true == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 2|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndNewTimeIsSooner()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData));

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds newTimeout = 900;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(true == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateTimerIfNewTimeIsSooner));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 2|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndNewTimeIsNotSooner()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData));

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds newTimeout = 1200;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(true == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateTimerIfNewTimeIsSooner));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 1|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateTimerIfNewTimeIsSoonerAndTimerIsNotSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds newTimeout = 1200;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(false == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateTimerIfNewTimeIsSooner));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 2|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndNewTimeIsLater()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData));

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds newTimeout = 1200;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(true == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateTimerIfNewTimeIsLater));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 2|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndNewTimeIsNotLater()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData));

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds newTimeout = 900;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(true == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateTimerIfNewTimeIsLater));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 1|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateTimerIfNewTimeIsLaterAndTimerIsNotSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds newTimeout = 1200;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(false == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateTimerIfNewTimeIsLater));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 2|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndNewTimeIsSooner()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData));

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds newTimeout = 900;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(true == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateAlwaysNoTimeoutChange));

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 2|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndNewTimeIsLater()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      const Milliseconds timeout = 1000;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData));

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds newTimeout = 1200;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(true == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateAlwaysNoTimeoutChange));

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 2|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerUpdateAlwaysNoTimeoutChangeAndTimerIsNotSet()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds newTimeout = 1200;

      const IQueueTimers::UserData newUserData = 2;

      THROW_ON_FAILURE_EX(false == timerQueue.UpdateTimer(handle, timer, newTimeout, newUserData, IQueueTimers::UpdateAlwaysNoTimeoutChange));

      timer.CheckNoResults();

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(newTimeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount: 0|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTimeout) + _T("|"));

      timer.CheckResult(_T("|OnTimer: 2|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckResult(_T("|OnTimer: 1|"));

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandling()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 1000;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingTicksFasterThanGranularity()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 1000;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      Milliseconds now = 0;

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      const Milliseconds expectedAbsoluteTimeout = now + expectedTimeout;

      while (++now < expectedAbsoluteTimeout)
      {
         tickProvider.SetTickCount(now);

         const Milliseconds currentTimeout = expectedAbsoluteTimeout - now;

         THROW_ON_FAILURE_EX(currentTimeout == timerQueue.GetNextTimeout());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         timer.CheckNoResults();
      }

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingTicksFasterThanGranularityMultipleTimers()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer1;

      const Milliseconds timeout1 = 1000;

      const IQueueTimers::UserData userData1 = 1;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer1, timeout1, userData1);

      const IQueueTimers::UserData userData2 = 2;

      Mock::CLoggingCallbackTimer timer2;

      const Milliseconds timeout2 = timeout1 + T::timerGranularity;

      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer2, timeout2, userData2);

      Milliseconds now = 0;

      {
         const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout1);

         THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         timer1.CheckNoResults();
         timer2.CheckNoResults();

         const Milliseconds expectedAbsoluteTimeout = now + expectedTimeout;

         while (++now < expectedAbsoluteTimeout)
         {
            tickProvider.SetTickCount(now);

            const Milliseconds currentTimeout = expectedAbsoluteTimeout - now;

            THROW_ON_FAILURE_EX(currentTimeout == timerQueue.GetNextTimeout());

            tickProvider.CheckResult(_T("|GetTickCount|"));

            THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

            tickProvider.CheckResult(_T("|GetTickCount|"));

            timer1.CheckNoResults();
            timer2.CheckNoResults();
         }

         tickProvider.SetTickCount(now);

         THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         const Milliseconds expectedTimeout2 = CalculateExpectedTimeout(timeout2, now, 0);

         THROW_ON_FAILURE_EX(expectedTimeout2 == timerQueue.GetNextTimeout());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         timer1.CheckNoResults();
         timer2.CheckNoResults();

         timerQueue.HandleTimeouts();

         timer1.CheckResult(_T("|OnTimer: 1|"));
         timer2.CheckNoResults();

         tickProvider.CheckNoResults();

         THROW_ON_FAILURE_EX(expectedTimeout2 == timerQueue.GetNextTimeout());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         tickProvider.CheckNoResults();

         timerQueue.EndTimeoutHandling();

         timer1.CheckNoResults();
         timer2.CheckNoResults();

         tickProvider.CheckNoResults();
      }
      {
         const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout2, now, 0);

         THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         timer1.CheckNoResults();
         timer2.CheckNoResults();

         const Milliseconds expectedAbsoluteTimeout = now + expectedTimeout;

         while (++now < expectedAbsoluteTimeout)
         {
            tickProvider.SetTickCount(now);

            const Milliseconds currentTimeout = expectedAbsoluteTimeout - now;

            THROW_ON_FAILURE_EX(currentTimeout == timerQueue.GetNextTimeout());

            tickProvider.CheckResult(_T("|GetTickCount|"));

            THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

            tickProvider.CheckResult(_T("|GetTickCount|"));

            timer1.CheckNoResults();
            timer2.CheckNoResults();
         }

         tickProvider.SetTickCount(now);

         THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

         THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

         tickProvider.CheckResult(_T("|GetTickCount|"));

         timer1.CheckNoResults();
         timer2.CheckNoResults();

         timerQueue.HandleTimeouts();

         timer1.CheckNoResults();
         timer2.CheckResult(_T("|OnTimer: 2|"));

         tickProvider.CheckNoResults();

         THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

         tickProvider.CheckNoResults();

         timerQueue.EndTimeoutHandling();

         timer1.CheckNoResults();
         timer2.CheckNoResults();

         tickProvider.CheckNoResults();
      }

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle1));
      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle2));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingEndTimeoutHandling()
{
   // You do NOT need to call HandleTimeout() on the timeoutHandle that you
   // get from BeginTimeoutHandling()

   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestMultipleCallsToBeginTimeoutHandlingWithoutEndTimeoutHandling()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckNoResults();

      timer.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestMultipleCallsToEndTimeoutHandling()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      timerQueue.EndTimeoutHandling();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestMultipleCallsToHandleTimeout()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      timerQueue.HandleTimeouts();

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingSetTimerSameTimerNow()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      // now call set timer to set a new timer whilst the current time is going off...
      // note that this should return false (not currently set) and the new timer and
      // user data should not affect the timer that is in the process of going off.

      Mock::CLoggingCallbackTimer timer2;

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer2, 0, 2, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

      expectedTimeout = CalculateExpectedTimeout(0, now, now);

      CheckTickProviderSetTimerResults(tickProvider, now);

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();
      timer2.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckNoResults();
      timer2.CheckResult(_T("|OnTimer: 2|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingSetTimerSameTimerLater()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      // now call set timer to set a new timer whilst the current time is going off...
      // note that this should return false (not currently set) and the new timer and
      // user data should not affect the timer that is in the process of going off.

      Mock::CLoggingCallbackTimer timer2;

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer2, timeout, 2, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

      expectedTimeout = CalculateExpectedTimeout(timeout, now, now);

      CheckTickProviderSetTimerResults(tickProvider, now);

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();
      timer2.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckNoResults();
      timer2.CheckResult(_T("|OnTimer: 2|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingSetTimerNewTimerNow()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      IQueueTimers::Handle handle2 = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      // now call set timer to set a new timer whilst the current time is going off...
      // note that this should return false (not currently set) and the new timer and
      // user data should not affect the timer that is in the process of going off.

      Mock::CLoggingCallbackTimer timer2;

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle2, timer2, 0, 2, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

      expectedTimeout = CalculateExpectedTimeout(0, now, now);

      CheckTickProviderSetTimerResults(tickProvider, now);

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();
      timer2.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckNoResults();
      timer2.CheckResult(_T("|OnTimer: 2|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle1));
      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle2));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingSetTimerNewTimerLater()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      IQueueTimers::Handle handle2 = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      // now call set timer to set a new timer whilst the current time is going off...
      // note that this should return false (not currently set) and the new timer and
      // user data should not affect the timer that is in the process of going off.

      Mock::CLoggingCallbackTimer timer2;

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle2, timer2, timeout, 2, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

      expectedTimeout = CalculateExpectedTimeout(timeout, now, now);

      CheckTickProviderSetTimerResults(tickProvider, now);

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();
      timer2.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckNoResults();
      timer2.CheckResult(_T("|OnTimer: 2|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle1));
      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle2));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingCancelTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      // now call cancel timer to cancel the timer that is going off...
      // Note that this should return false (not currently set) and should not
      // affect the timer that is in the process of going off.

      THROW_ON_FAILURE_EX(false == timerQueue.CancelTimer(handle));

      tickProvider.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingDestroyTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      // now call destroy timer to destroy the timer that is going off...
      // Note that this should return false (not currently set) and should NOT
      // affect the timer that is in the process of going off, but SHOULD result
      // in all resources being cleaned up when the time has gone off.

      IQueueTimers::Handle handleCopy = handle;

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));

      // This will always fail as the first call sets the handle to zero...

      THROW_ON_NO_EXCEPTION_EX_1(timerQueue.DestroyTimer, handle);

      if (T::handleValidationEnabled)
      {
         // This fails because although the handle is still in the valid handles map
         // it has already been flagged as deleted, and so is no longer valid...

         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.DestroyTimer, handleCopy);
      }

      tickProvider.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      if (T::handleValidationEnabled)
      {
         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.DestroyTimer, handleCopy);
      }
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestHandleTimeoutSetTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      // now call set timer to set a new timer whilst the current time is going off...
      // note that this should return false (not currently set) and the new timer and
      // user data should not affect the timer that is in the process of going off.

      Mock::CLoggingCallbackTimer timer2;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer2, timeout, 2));

      expectedTimeout = CalculateExpectedTimeout(timeout, now, now);

      CheckTickProviderSetTimerResults(tickProvider, now);

      timer2.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();
      timer2.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckNoResults();
      timer2.CheckResult(_T("|OnTimer: 2|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();
      timer2.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestHandleTimeoutSetTimerInOnTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      // Set up so that set timer is called from within OnTimer and it resets the current timer
      // note that this should return false (not currently set) and the new timer and
      // user data should not affect the timer that is in the process of going off.

      timer.SetTimerInOnTimer(timerQueue, handle, 500, 2);

      expectedTimeout = CalculateExpectedTimeout(500, now, now);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|TimerSet|"));

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 2|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestHandleTimeoutSetTimerTwiceInOnTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      // Set up so that set timer is called from within OnTimer and it resets the current timer
      // note that this should return false (not currently set) and the new timer and
      // user data should not affect the timer that is in the process of going off.

      timer.SetTimerTwiceInOnTimer(timerQueue, handle, 500, 100, 2);

      expectedTimeout = CalculateExpectedTimeout(100, now, now);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|TimerSet|TimerSet|"));

      tickProvider.CheckResult(_T("|GetTickCount|GetTickCount|"));

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 2|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestHandleTimeoutCancelTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      // now call cancel timer to cancel the timer that is going off...
      // Note that this should return false (not currently set) and should not
      // affect the timer that is in the process of going off.

      THROW_ON_FAILURE_EX(false == timerQueue.CancelTimer(handle));

      tickProvider.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestHandleTimeoutDestroyTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      // now call destroy timer to destroy the timer that is going off...
      // Note that this should return false (not currently set) and should NOT
      // affect the timer that is in the process of going off, but SHOULD result
      // in all resources being cleaned up when the time has gone off.

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));

      if (T::handleValidationEnabled)
      {
         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.DestroyTimer, handle);
      }

      tickProvider.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      if (T::handleValidationEnabled)
      {
         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.DestroyTimer, handle);
      }
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelExpiredTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckResult(_T("|OnTimer: 1|"));

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(false == timerQueue.CancelTimer(handle, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

      timer.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle, &firstToExpireHasChanged));

      THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestGetMaxTimeout()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      THROW_ON_FAILURE_EX(T::maxTimeout == timerQueue.GetMaximumTimeout());

      tickProvider.CheckNoResults();
   }

   THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestMaxTimeout()
{
   Mock::CMockTimerQueueMonitor monitor;

   const Milliseconds initialTickCount = 1000;

   P tickProvider(initialTickCount);

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider, initialTickCount);

      const Milliseconds maxTimeout = timerQueue.GetMaximumTimeout();

      Mock::CLoggingCallbackTimer timer;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, maxTimeout, userData);

//      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      const Milliseconds illegalTimeout = maxTimeout + 1;

      THROW_ON_NO_EXCEPTION_EX_4(timerQueue.SetTimer, handle, timer, illegalTimeout, 1);

      CheckTickProviderFailedSetTimerResults(tickProvider, initialTickCount);

      THROW_ON_FAILURE_EX(true == timerQueue.CancelTimer(handle));

      THROW_ON_NO_EXCEPTION_EX_4(timerQueue.SetTimer, handle, timer, illegalTimeout, 1);

      CheckTickProviderFailedSetTimerResults(tickProvider, initialTickCount);

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));

      timer.CheckNoResults();
      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestMultipleTimers()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer1;
      Mock::CLoggingCallbackTimer timer2;
      Mock::CLoggingCallbackTimer timer3;
      Mock::CLoggingCallbackTimer timer4;
      Mock::CLoggingCallbackTimer timer5;
      Mock::CLoggingCallbackTimer timer6;

      const Milliseconds timeout1 = 100;
      const Milliseconds timeout2 = 150;
      const Milliseconds timeout3 = 175;     // must be at least timer granularity apart!
      const Milliseconds timeout4 = 200;
      const Milliseconds timeout5 = 300;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer1, timeout5, 1);
      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer2, timeout1, 2);
      IQueueTimers::Handle handle3 = CreateAndSetTimer(tickProvider, timerQueue, timer3, timeout4, 3);
      IQueueTimers::Handle handle4 = CreateAndSetTimer(tickProvider, timerQueue, timer4, timeout2, 4);
      IQueueTimers::Handle handle5 = CreateAndSetTimer(tickProvider, timerQueue, timer5, timeout2, 5);
      IQueueTimers::Handle handle6 = CreateAndSetTimer(tickProvider, timerQueue, timer6, timeout3, 6);

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout1);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer1.CheckNoResults();
      timer2.CheckNoResults();
      timer3.CheckNoResults();
      timer4.CheckNoResults();
      timer5.CheckNoResults();
      timer6.CheckNoResults();

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue, !T::beginTimeoutHandlesAllInOneCall);

      CheckTickProviderHandleTimeoutsResults(1, tickProvider, now);

      timer1.CheckNoResults();
      timer2.CheckResult(_T("|OnTimer: 2|"));
      timer3.CheckNoResults();
      timer4.CheckNoResults();
      timer5.CheckNoResults();
      timer6.CheckNoResults();

      expectedTimeout = CalculateExpectedTimeout(timeout2, now);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout + 5;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue, !T::beginTimeoutHandlesAllInOneCall);

      CheckTickProviderHandleTimeoutsResults(1, tickProvider, now);

      timer1.CheckNoResults();
      timer2.CheckNoResults();
      timer3.CheckNoResults();
      timer4.CheckResult(_T("|OnTimer: 4|"));
      timer5.CheckResult(_T("|OnTimer: 5|"));
      timer6.CheckNoResults();

      expectedTimeout = CalculateExpectedTimeout(timeout3, now);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      expectedTimeout = CalculateExpectedTimeout(timeout4, now);

      now += expectedTimeout + 1;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue, !T::beginTimeoutHandlesAllInOneCall);

      CheckTickProviderHandleTimeoutsResults(2, tickProvider, now);

      timer1.CheckNoResults();
      timer2.CheckNoResults();
      timer3.CheckResult(_T("|OnTimer: 3|"));
      timer4.CheckNoResults();
      timer5.CheckNoResults();
      timer6.CheckResult(_T("|OnTimer: 6|"));

      expectedTimeout = CalculateExpectedTimeout(timeout5, now);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue, !T::beginTimeoutHandlesAllInOneCall);

      CheckTickProviderHandleTimeoutsResults(1, tickProvider, now, false);

      timer1.CheckResult(_T("|OnTimer: 1|"));
      timer2.CheckNoResults();
      timer3.CheckNoResults();
      timer4.CheckNoResults();
      timer5.CheckNoResults();
      timer6.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle1));
      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle2));
      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle3));
      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle4));
      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle5));
      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle6));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestResetTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout1, userData);

      const Milliseconds expectedTimeout1 = CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout1 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      const Milliseconds timeout2 = 90;

      THROW_ON_FAILURE_EX(true == timerQueue.SetTimer(handle, timer, timeout2, 2));

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout2 = CalculateExpectedTimeout(timeout2);

      THROW_ON_FAILURE_EX(expectedTimeout2 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      Milliseconds now = expectedTimeout2;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckResult(_T("|OnTimer: 2|"));

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      const Milliseconds timeout3 = 110;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout3, 3));

      CheckTickProviderSetTimerResults(tickProvider, expectedTimeout2);

      const Milliseconds expectedTimeout3 = CalculateExpectedTimeout(timeout3, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout3 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now += expectedTimeout3;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckResult(_T("|OnTimer: 3|"));

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestOneShotTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      timerQueue.SetTimer(timer, timeout, 1);

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckResult(_T("|OnTimer: 1|"));

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginTimeoutHandlingHandleTimeoutEndTimeoutHandlingOneShotTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      timerQueue.SetTimer(timer, timeout, 1);

      CheckTickProviderSetTimerResults(tickProvider);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(false == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckNoResults();

      timerQueue.HandleTimeouts();

      timer.CheckResult(_T("|OnTimer: 1|"));

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      timerQueue.EndTimeoutHandling();

      timer.CheckNoResults();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestActiveTimersAtDestructionTime()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      const IQueueTimers::Handle handle2 = timerQueue.CreateTimer();

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle2);

      timerQueue.SetTimer(timer, 250, 1);

      timerQueue.SetTimer(timer, 2500, 1);

      HandleTimeouts(timerQueue);

      timer.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestMonitoring()
{
   if (!T::monitoringEnabled)
   {
      SKIP_TEST_EX(_T("Monitoring is not enabled"));
   }

   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      Mock::CLoggingCallbackTimer timer;

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      monitor.CheckResult(_T("|OnTimerCreated|"));

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle);

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, 100, 1));

      monitor.CheckResult(_T("|OnTimerSet|"));

      THROW_ON_FAILURE_EX(true == timerQueue.SetTimer(handle, timer, 200, 1));

      monitor.CheckResult(_T("|OnTimerSet: Was Pending|"));

      THROW_ON_FAILURE_EX(true == timerQueue.CancelTimer(handle));

      monitor.CheckResult(_T("|OnTimerCancelled: Was Pending|"));

      THROW_ON_FAILURE_EX(false == timerQueue.CancelTimer(handle));

      monitor.CheckResult(_T("|OnTimerCancelled|"));

      const Milliseconds timeout = 100;

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, 1));

      monitor.CheckResult(_T("|OnTimerSet|"));

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      Milliseconds now = expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      HandleTimeouts(timerQueue);

      timer.CheckResult(_T("|OnTimer: 1|"));

      monitor.CheckResult(_T("|OnTimer|"));

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle));

      monitor.CheckResult(_T("|OnTimerDestroyed|OnTimerDeleted|"));

      handle = timerQueue.CreateTimer();

      monitor.CheckResult(_T("|OnTimerCreated|"));

      THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle);

      THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, 1));

      monitor.CheckResult(_T("|OnTimerSet|"));

      THROW_ON_FAILURE_EX(true == timerQueue.DestroyTimer(handle));

      monitor.CheckResult(_T("|OnTimerDestroyed: Was Pending|OnTimerDeleted|"));

      timerQueue.SetTimer(timer, timeout, 2);

      monitor.CheckResult(_T("|OnTimerCreated|OnOneOffTimerSet|"));

      expectedTimeout = CalculateExpectedTimeout(timeout, now, now);

      now += expectedTimeout;

      tickProvider.SetTickCount(now);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      HandleTimeouts(timerQueue);

      timer.CheckResult(_T("|OnTimer: 2|"));

      monitor.CheckResult(_T("|OnTimer|OnTimerDeleted|"));

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      timerQueue.SetTimer(timer, timeout, 3);

      monitor.CheckResult(_T("|OnTimerCreated|OnOneOffTimerSet|"));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      CheckDestructionResults(
         monitor,
         _T("|OnTimer|OnTimerDeleted|"));       // The pending 'one off' timer is fired during shutdown and then deleted in the destructor

      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());

   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelOneOfManyTimersAndThenHandleTimeouts()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, 1);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, 2);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      IQueueTimers::Handle handle3 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, 3);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.CancelTimer(handle2));

      timer.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_IF_NOT_EQUAL_EX(0, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      if (T::timersAtSameTimeAreExpiredInOrderSet)
      {
         timer.CheckResult(_T("|OnTimer: 1|OnTimer: 3|"));
      }
      else
      {
         timer.CheckResult(_T("|OnTimer: 3|OnTimer: 1|"));
      }

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle1));

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle2));

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle3));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelOneOfManyTimersAndThenBeginTimeoutHandling()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, 1);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, 2);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      IQueueTimers::Handle handle3 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, 3);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.CancelTimer(handle2));

      timer.CheckNoResults();

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      THROW_ON_FAILURE_EX(0 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      THROW_ON_FAILURE_EX(true == timerQueue.BeginTimeoutHandling());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timerQueue.HandleTimeouts();

      if (T::timersAtSameTimeAreExpiredInOrderSet)
      {
         timer.CheckResult(_T("|OnTimer: 1|OnTimer: 3|"));
      }
      else
      {
         timer.CheckResult(_T("|OnTimer: 3|OnTimer: 1|"));
      }

      timerQueue.EndTimeoutHandling();

      tickProvider.CheckNoResults();

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle1));

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle2));

      THROW_ON_FAILURE_EX(false == timerQueue.DestroyTimer(handle3));
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestDestroyTimerDuringOnTimerInHandleTimeouts()
{
   Mock::CMockTimerQueueMonitor monitor;

   P tickProvider;

   tickProvider.logTickCount = false;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(tickProvider);

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout = 100;

      const IQueueTimers::UserData userData = 1;

      IQueueTimers::Handle handle = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout, userData);

      timer.DestroyTimerInOnTimer(timerQueue, handle);

      const Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout);

      THROW_IF_NOT_EQUAL_EX(expectedTimeout, timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      tickProvider.SetTickCount(expectedTimeout);

      HandleTimeouts(timerQueue);

      tickProvider.CheckResult(_T("|GetTickCount|"));

      timer.CheckResult(_T("|OnTimer: 1|TimerDestroyed|"));

      tickProvider.CheckNoResults();

      if (T::handleValidationEnabled)
      {
         THROW_ON_NO_EXCEPTION_EX_1(timerQueue.DestroyTimer, handle);
      }
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimerFirstTimerChanged()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      Milliseconds now = 0;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout1, 1, now);

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now = 200;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout = CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now set another timer for the timeout, this should be set for now + timeout NOT 0 + timeout even
      // though the timer wheel thinks that the current time is 0.

      const Milliseconds timeout2 = 500;

      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout2, 2, now);

      expectedTimeout = CalculateExpectedTimeout(timeout2, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now the test..

      // set timer 2 again and it should say that the first timer was changed... Note that it MUST change by more than
      // the granularity and move slots in the wheel...

      bool firstToExpireHasChanged = false;

      timerQueue.SetTimer(handle2, timer, timeout2 - 100, 1, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged);

      THROW_IF_NOT_EQUAL_EX(firstToExpireHasChanged, true);

      expectedTimeout = CalculateExpectedTimeout(timeout2 - 100, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerQueue.GetNextTimeout());

      (void)handle1;
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimerFirstTimerNotChanged()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      Milliseconds now = 0;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout1, 1, now);

      Milliseconds expectedTimeout = CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now = 200;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout = CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now set another timer for the timeout, this should be set for now + timeout NOT 0 + timeout even
      // though the timer wheel thinks that the current time is 0.

      const Milliseconds timeout2 = 500;

      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout2, 2, now);

      expectedTimeout = CalculateExpectedTimeout(timeout2, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now the test..

      // set timer 1 again and it should say that the first timer was not changed...

      bool firstToExpireHasChanged = false;

      timerQueue.SetTimer(handle1, timer, timeout1 - 10, 1, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged);

      THROW_IF_NOT_EQUAL_EX(firstToExpireHasChanged, false);

      THROW_ON_FAILURE_EX(expectedTimeout == timerQueue.GetNextTimeout());

      (void)handle2;
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelTimerFirstTimerChanged()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      Mock::CLoggingCallbackTimer timer;

      const Milliseconds timeout1 = 1000;

      Milliseconds now = 0;

      IQueueTimers::Handle handle1 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout1, 1, now);

      Milliseconds expectedTimeout1 = CalculateExpectedTimeout(timeout1);

      THROW_ON_FAILURE_EX(expectedTimeout1 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      now = 200;

      tickProvider.SetTickCount(now);        // time moves on

      expectedTimeout1 = CalculateExpectedTimeout(timeout1, now, 0);

      THROW_ON_FAILURE_EX(expectedTimeout1 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now set another timer for the timeout, this should be set for now + timeout NOT 0 + timeout even
      // though the timer wheel thinks that the current time is 0.

      const Milliseconds timeout2 = 500;

      IQueueTimers::Handle handle2 = CreateAndSetTimer(tickProvider, timerQueue, timer, timeout2, 2, now);

      Milliseconds expectedTimeout2 = CalculateExpectedTimeout(timeout2, now, now);

      THROW_ON_FAILURE_EX(expectedTimeout2 == timerQueue.GetNextTimeout());

      tickProvider.CheckResult(_T("|GetTickCount|"));

      // Now the test..

      // Cancel timer 2 and it should say that the first timer was changed...

      bool firstToExpireHasChanged = false;

      THROW_ON_FAILURE_EX(true == timerQueue.CancelTimer(handle2, &firstToExpireHasChanged));

      THROW_IF_NOT_EQUAL_EX(firstToExpireHasChanged, true);

      THROW_ON_FAILURE_EX(expectedTimeout1 == timerQueue.GetNextTimeout());

      (void)handle1;
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestShutdown()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      tickProvider.CheckNoResults();

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(timerQueue);

         facade.BeginShutdown();

         facade.CheckResult(_T("|BeginShutdown|BeginTimeoutHandling|"));

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         facade.CheckResult(_T("|WaitForShutdownToComplete|EndTimeoutHandling|"));
      }
   }

   tickProvider.CheckNoResults();

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestShutdownWithTimerSet()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      tickProvider.CheckNoResults();

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle, timer, 1000, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         facade.BeginShutdown();

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|OnTimer: 1 [Shutdown]|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestSetTimerAfterBeginShutdown()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle = facade.CreateTimer();

         tickProvider.CheckNoResults();

         log.CheckResult(_T("|[CreateTimer]|"));

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle, timer, 1000, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         facade.BeginShutdown();

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         {
            const IQueueTimers::UserData userData = 2;

            bool firstToExpireHasChanged = false;

            THROW_ON_NO_EXCEPTION_EX_6(facade.SetTimer, handle, timer, 500, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            log.CheckResult(_T("|[SetTimer]|"));
            tickProvider.CheckNoResults();
         }

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|OnTimer: 1 [Shutdown]|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
   }

   log.CheckNoResults();
   tickProvider.CheckNoResults();

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestOneShotSetTimerAfterBeginShutdown()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle = facade.CreateTimer();

         tickProvider.CheckNoResults();

         log.CheckResult(_T("|[CreateTimer]|"));

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle, timer, 1000, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         facade.BeginShutdown();

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         {
            const IQueueTimers::UserData userData = 2;

            bool firstToExpireHasChanged = false;

            THROW_ON_NO_EXCEPTION_EX_4(facade.SetTimer, timer, 500, userData, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            log.CheckResult(_T("|[SetTimer]|"));

            tickProvider.CheckNoResults();
         }

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|OnTimer: 1 [Shutdown]|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
   }

   log.CheckNoResults();
   tickProvider.CheckNoResults();

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestUpdateTimerAfterBeginShutdown()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle = facade.CreateTimer();

         tickProvider.CheckNoResults();

         log.CheckResult(_T("|[CreateTimer]|"));

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle, timer, 1000, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         facade.BeginShutdown();

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         {
            const IQueueTimers::UserData userData = 2;

            bool wasUpdated = false;

            bool firstToExpireHasChanged = false;

            THROW_ON_NO_EXCEPTION_EX_7(facade.UpdateTimer, handle, timer, 500, userData, IQueueTimers::UpdateAlways, &wasUpdated, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(false == wasUpdated);

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            log.CheckResult(_T("|[UpdateTimer]|"));
            tickProvider.CheckNoResults();
         }

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|OnTimer: 1 [Shutdown]|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
   }

   log.CheckNoResults();
   tickProvider.CheckNoResults();

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestCancelTimerAfterBeginShutdown()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle = facade.CreateTimer();

         tickProvider.CheckNoResults();

         log.CheckResult(_T("|[CreateTimer]|"));

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle, timer, 1000, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         facade.BeginShutdown();

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         {
            bool firstToExpireHasChanged = false;

            THROW_ON_NO_EXCEPTION_EX_2(facade.CancelTimer, handle, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            log.CheckResult(_T("|[CancelTimer]|"));

            tickProvider.CheckNoResults();
         }

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|OnTimer: 1 [Shutdown]|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
   }

   log.CheckNoResults();
   tickProvider.CheckNoResults();

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginShutdownAfterBeginTimeoutHandling()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(timerQueue);

         facade.BeginTimeoutHandling();

         facade.CheckResult(_T("|BeginTimeoutHandling|"));

         facade.BeginShutdown();

         facade.CheckResult(_T("|BeginShutdown|BeginTimeoutHandling|"));

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         facade.CheckResult(_T("|WaitForShutdownToComplete|EndTimeoutHandling|"));
      }
   }

   tickProvider.CheckNoResults();

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginShutdownAfterBeginTimeoutHandlingWithTimerSet()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle = timerQueue.CreateTimer();

         tickProvider.CheckNoResults();

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle, timer, 1000, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         facade.BeginTimeoutHandling();

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginTimeoutHandling]|"));

         facade.BeginShutdown();

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|OnTimer: 1 [Shutdown]|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginShutdownAfterBeginTimeoutHandlingSetTimerIsTimingOut()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle = timerQueue.CreateTimer();

         tickProvider.CheckNoResults();

         const Milliseconds timeout = 1000;

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         const Milliseconds timerExpiryTimeAllowingForGranularity = ((timeout / T::timerGranularity) * T::timerGranularity + T::timerGranularity);

         tickProvider.SetTickCount(timerExpiryTimeAllowingForGranularity);

         facade.BeginTimeoutHandling();                                                      // Concurrent timer expiry...

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginTimeoutHandling]|"));

         facade.BeginShutdown();

         tickProvider.CheckNoResults();                                                      // no more timers to accumulate

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|OnTimer: 1 [Shutdown]|[EndTimeoutHandling]|"));

         timerQueue.HandleTimeouts();                                                        // Concurrent timer expiry, facade would call wheel directly...

         facade.EndTimeoutHandling();                                                        // Concurrent timer expiry...

         log.CheckResult(_T("|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginShutdownAfterBeginTimeoutHandlingSetTimerIsTimingOutNewTimerAddedAfterBeginTimeoutHandling()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle = timerQueue.CreateTimer();

         tickProvider.CheckNoResults();

         const Milliseconds timeout = 1000;

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         const Milliseconds timerExpiryTimeAllowingForGranularity = ((timeout / T::timerGranularity) * T::timerGranularity + T::timerGranularity);

         tickProvider.SetTickCount(timerExpiryTimeAllowingForGranularity);

         facade.BeginTimeoutHandling();                                                      // Concurrent timer expiry...

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginTimeoutHandling]|"));


         {
            const IQueueTimers::UserData userData = 2;

            bool firstToExpireHasChanged = false;

            facade.SetTimer(timer, timeout, userData, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         facade.BeginShutdown();

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         timerQueue.HandleTimeouts();                                                        // Concurrent timer expiry, facade would call wheel directly...

         log.CheckResult(_T("|OnTimer: 1 [Shutdown]|OnTimer: 2 [Shutdown]|"));

         facade.EndTimeoutHandling();                                                        // Concurrent timer expiry...

         log.CheckResult(_T("|[EndTimeoutHandling]|"));

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

inline JetByteTools::Milliseconds CalculateTimeoutFromBaseAtNow(
   const JetByteTools::Milliseconds base,
   const JetByteTools::Milliseconds now,
   const JetByteTools::Milliseconds timeout)
{
   return base + timeout - now;
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestBeginShutdownAfterBeginTimeoutHandlingMultipleTimers()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle1 = timerQueue.CreateTimer();
         IQueueTimers::Handle handle2 = timerQueue.CreateTimer();
         IQueueTimers::Handle handle3 = timerQueue.CreateTimer();
         IQueueTimers::Handle handle4 = timerQueue.CreateTimer();
         IQueueTimers::Handle handle5 = timerQueue.CreateTimer();

         tickProvider.CheckNoResults();

         const Milliseconds firstTimeout = 1000;

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, 0, firstTimeout);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle1, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 2;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, 0, firstTimeout + 100);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle2, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 3;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, 0, firstTimeout + 2000);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle3, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 4;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, 0, firstTimeout + 10);

            facade.SetTimer(timer, timeout, userData, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         const Milliseconds timerExpiryTimeAllowingForGranularity = ((firstTimeout / T::timerGranularity) * T::timerGranularity + T::timerGranularity);

         const auto now = timerExpiryTimeAllowingForGranularity;

         tickProvider.SetTickCount(now);

         facade.BeginTimeoutHandling();                                                      // Concurrent timer expiry...

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginTimeoutHandling]|"));

         // This will have collected timers with user data 1 & 4

         {
            const IQueueTimers::UserData userData = 5;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, now, firstTimeout + 1000);

            facade.SetTimer(timer, timeout, userData, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 6;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, now, firstTimeout + 2250);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle4, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 7;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, now, firstTimeout + 3000);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle5, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         facade.BeginShutdown();

         // We have now collected the rest of the timers, the eventual processing should be:
         // 1, 4, 2, 5, 3, 6, 7

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginShutdown]|[BeginTimeoutHandling]|"));

         timerQueue.HandleTimeouts();                                                        // Concurrent timer expiry, facade would call wheel directly...

         log.CheckResult(_T("|OnTimer: 1 [Shutdown]|OnTimer: 4 [Shutdown]|OnTimer: 2 [Shutdown]|OnTimer: 5 [Shutdown]|OnTimer: 3 [Shutdown]|OnTimer: 6 [Shutdown]|OnTimer: 7 [Shutdown]|"));

         facade.EndTimeoutHandling();                                                        // Concurrent timer expiry...

         log.CheckResult(_T("|[EndTimeoutHandling]|"));

         THROW_ON_FAILURE_EX(true == facade.WaitForShutdownToComplete(INFINITE));

         log.CheckResult(_T("|[WaitForShutdownToComplete]|[EndTimeoutHandling]|"));
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
      tickProvider.CheckNoResults();
   }

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::TestShutdownOccursInDestructor()
{
   P tickProvider;

   tickProvider.logTickCount = false;

   Mock::CMockTimerQueueMonitor monitor;

   JetByteTools::Test::CTestLog log;

   Mock::CLoggingCallbackTimer timer(log);

   timer.supportsTimersFiringDuringShutdown = true;

   {
      Q timerQueue(monitor, tickProvider);

      CheckConstructionResults(monitor, tickProvider);

      THROW_ON_FAILURE_EX(INFINITE == timerQueue.GetNextTimeout());

      {
         // We operate through the facade as it logs the calls made by the underlying timer wheel

         Mock::CTestTimerQueueFacade facade(log, timerQueue);

         IQueueTimers::Handle handle1 = timerQueue.CreateTimer();
         IQueueTimers::Handle handle2 = timerQueue.CreateTimer();
         IQueueTimers::Handle handle3 = timerQueue.CreateTimer();
         IQueueTimers::Handle handle4 = timerQueue.CreateTimer();
         IQueueTimers::Handle handle5 = timerQueue.CreateTimer();

         tickProvider.CheckNoResults();

         const Milliseconds firstTimeout = 1000;

         {
            const IQueueTimers::UserData userData = 1;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, 0, firstTimeout);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle1, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(true == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 2;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, 0, firstTimeout + 100);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle2, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 3;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, 0, firstTimeout + 2000);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle3, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 4;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, 0, firstTimeout + 10);

            facade.SetTimer(timer, timeout, userData, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         const Milliseconds timerExpiryTimeAllowingForGranularity = ((firstTimeout / T::timerGranularity) * T::timerGranularity + T::timerGranularity);

         const auto now = timerExpiryTimeAllowingForGranularity;

         tickProvider.SetTickCount(now);

         facade.BeginTimeoutHandling();                                                      // Concurrent timer expiry...

         tickProvider.CheckResult(_T("|GetTickCount|"));

         log.CheckResult(_T("|[BeginTimeoutHandling]|"));

         // This will have collected timers with user data 1 & 4

         {
            const IQueueTimers::UserData userData = 5;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, now, firstTimeout + 1000);

            facade.SetTimer(timer, timeout, userData, &firstToExpireHasChanged);

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 6;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, now, firstTimeout + 2250);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle4, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }

         {
            const IQueueTimers::UserData userData = 7;

            bool firstToExpireHasChanged = false;

            const auto timeout = CalculateTimeoutFromBaseAtNow(0, now, firstTimeout + 3000);

            THROW_ON_FAILURE_EX(false == facade.SetTimer(handle5, timer, timeout, userData, IQueueTimers::SetTimerAlways, &firstToExpireHasChanged));

            THROW_ON_FAILURE_EX(false == firstToExpireHasChanged);

            CheckTickProviderSetTimerResults(tickProvider);

            log.CheckResult(_T("|[SetTimer]|"));
         }
      }

      log.CheckResult(_T("|[~CTestTimerQueueFacade]|"));
      tickProvider.CheckNoResults();
   }
   // Shutdown is triggered in the destructor
   // We will now collect the rest of the timers, the eventual processing should be:
   // 1, 4, 2, 5, 3, 6, 7

   tickProvider.CheckResult(_T("|GetTickCount|"));

   timer.CheckResult(_T("|OnTimer: 1 [Shutdown]|OnTimer: 4 [Shutdown]|OnTimer: 2 [Shutdown]|OnTimer: 5 [Shutdown]|OnTimer: 3 [Shutdown]|OnTimer: 6 [Shutdown]|OnTimer: 7 [Shutdown]|"));

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

// Performance tests

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::PerfTestCreateTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   monitor.logMessages = false;

   P tickProvider;

   tickProvider.logMessages = false;

   Milliseconds totalTime = 0;

   const size_t numRuns = JETBYTE_PERF_NUM_TEST_RUNS;

   for (size_t y = 0; y < numRuns; ++y)
   {
      Q timerQueue(monitor, tickProvider);

      CPerformanceCounter counter(CPerformanceCounter::LockThreadToOneCPU);

      for (size_t i = 0; i < 100000; ++i)
      {
         IQueueTimers::Handle handle = timerQueue.CreateTimer();

         (void)handle;
      }

      const DWORD timeTaken = counter.GetElapsedTimeAsDWORD();

      totalTime += timeTaken;

      #if JETBYTE_TEST_SHOW_INDIVIDUAL_TIMES
      OutputEx(T::shortName + ToString(timeTaken) + _T("ms - CreateTimer (100,000 calls)"));
      #endif
   }

   OutputEx(T::shortName + ToString(totalTime/numRuns) + _T("ms - CreateTimer (100,000 calls - average of ") + ToString(numRuns) + _T(" runs)"));

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::PerfTestSetTimer()
{
   Mock::CMockTimerQueueMonitor monitor;

   monitor.logMessages = false;

   Mock::CLoggingCallbackTimer timer;

   P tickProvider;

   tickProvider.logMessages = false;

   Milliseconds totalTime = 0;

   const size_t numRuns = JETBYTE_PERF_NUM_TEST_RUNS;

   for (size_t y = 0; y < numRuns; ++y)
   {
      Q timerQueue(monitor, tickProvider);

      IQueueTimers::Handle handle = timerQueue.CreateTimer();

      CPerformanceCounter counter(CPerformanceCounter::LockThreadToOneCPU);

      for (size_t i = 0; i < 100000; ++i)
      {
         timerQueue.SetTimer(handle, timer, static_cast<Milliseconds>(i % 4000), 0);
      }

      const DWORD timeTaken = counter.GetElapsedTimeAsDWORD();

      totalTime += timeTaken;

      #if JETBYTE_TEST_SHOW_INDIVIDUAL_TIMES
      OutputEx(T::shortName + ToString(timeTaken) + _T("ms - SetTimer (100,000 calls)"));
      #endif
   }

   OutputEx(T::shortName + ToString(totalTime/numRuns) + _T("ms - SetTimer (100,000 calls - average of ") + ToString(numRuns) + _T(" runs)"));

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::PerfTestSetDifferentTimers()
{
   Mock::CMockTimerQueueMonitor monitor;

   monitor.logMessages = false;

   Mock::CLoggingCallbackTimer timer;

   P tickProvider;

   tickProvider.logMessages = false;

   Milliseconds totalTime = 0;

   const size_t numRuns = JETBYTE_PERF_NUM_TEST_RUNS;

   for (size_t y = 0; y < numRuns; ++y)
   {
      Q timerQueue(monitor, tickProvider);

      typedef std::vector<IQueueTimers::Handle> Handles;

      Handles handles;

      static const size_t s_numHandles = 1000;

      handles.resize(s_numHandles);

      for (size_t i = 0; i < s_numHandles; ++i)
      {
         handles[i] = timerQueue.CreateTimer();
      }

      {
         CPerformanceCounter counter(CPerformanceCounter::LockThreadToOneCPU);

         for (size_t i = 0; i < 100000; ++i)
         {
            timerQueue.SetTimer(handles[i % s_numHandles], timer, static_cast<Milliseconds>(i % 4000), 0);
         }

         const DWORD timeTaken = counter.GetElapsedTimeAsDWORD();

         totalTime += timeTaken;

         #if JETBYTE_TEST_SHOW_INDIVIDUAL_TIMES
         OutputEx(T::shortName + ToString(timeTaken) + _T("ms - SetTimer (Different timers) (100,000 calls)"));
         #endif
      }

      for (size_t i = 0; i < s_numHandles; ++i)
      {
         timerQueue.DestroyTimer(handles[i]);
      }
   }

   OutputEx(T::shortName + ToString(totalTime/numRuns) + _T("ms - SetTimer (Different timers) (100,000 calls - average of ") + ToString(numRuns) + _T(" runs)"));

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::PerfTestSetDifferentTimersSameTimes()
{
   Mock::CMockTimerQueueMonitor monitor;

   monitor.logMessages = false;

   Mock::CLoggingCallbackTimer timer;

   P tickProvider;

   tickProvider.logMessages = false;

   Milliseconds totalTime = 0;

   const size_t numRuns = JETBYTE_PERF_NUM_TEST_RUNS;

   for (size_t y = 0; y < numRuns; ++y)
   {
      Q timerQueue(monitor, tickProvider);

      typedef std::vector<IQueueTimers::Handle> Handles;

      Handles handles;

      static const size_t s_numHandles = 1000;

      handles.resize(s_numHandles);

      for (size_t i = 0; i < s_numHandles; ++i)
      {
         handles[i] = timerQueue.CreateTimer();
      }

      {
         CPerformanceCounter counter(CPerformanceCounter::LockThreadToOneCPU);

         for (size_t i = 0; i < 100; ++i)
         {
            for (size_t x = 0; x < s_numHandles; ++x)
            {
               timerQueue.SetTimer(handles[x], timer, static_cast<Milliseconds>(((1 + i) * 100) % 4000), 0);
            }
         }

         const DWORD timeTaken = counter.GetElapsedTimeAsDWORD();

         totalTime += timeTaken;

         #if JETBYTE_TEST_SHOW_INDIVIDUAL_TIMES
         OutputEx(T::shortName + ToString(timeTaken) + _T("ms - SetTimer (Different timers, same times) (100,000 calls)"));
         #endif
      }

      for (size_t i = 0; i < s_numHandles; ++i)
      {
         timerQueue.DestroyTimer(handles[i]);
      }
   }

   OutputEx(T::shortName + ToString(totalTime/numRuns) + _T("ms - SetTimer (Different timers, same times) (100,000 calls - average of ") + ToString(numRuns) + _T(" runs)"));

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::PerfTestHandleTimeouts()
{
   Mock::CMockTimerQueueMonitor monitor;

   monitor.logMessages = false;

   P tickProvider;

   tickProvider.logMessages = false;

   Milliseconds now = 0;

   Milliseconds totalTime = 0;

   const size_t numRuns = JETBYTE_PERF_NUM_TEST_RUNS;

   for (size_t y = 0; y < numRuns; ++y)
   {
      Q timerQueue(monitor, tickProvider);

      Mock::CLoggingCallbackTimer timer;

      timer.logMessage = false;

      typedef std::vector<IQueueTimers::Handle> Handles;

      Handles handles;

      static const size_t s_numHandles = 100000;

      handles.resize(s_numHandles);

      for (size_t i = 0; i < s_numHandles; ++i)
      {
         handles[i] = timerQueue.CreateTimer();

         timerQueue.SetTimer(handles[i], timer, static_cast<Milliseconds>(i % 4000), 0);
      }

      {
         CPerformanceCounter counter(CPerformanceCounter::LockThreadToOneCPU);

         Milliseconds nextTimeout = timerQueue.GetNextTimeout();

         while (nextTimeout != INFINITE)
         {
            now += nextTimeout;

            tickProvider.SetTickCount(now);

            HandleTimeouts(timerQueue);

            #if JETBYTE_TEST_SHOW_NUM_TIMER_EVENTS
            OutputEx(ToString(timer.GetNumTimerEvents()));
            #endif

            nextTimeout = timerQueue.GetNextTimeout();
         }

         THROW_ON_FAILURE_EX(s_numHandles == timer.GetNumTimerEvents());

         const DWORD timeTaken = counter.GetElapsedTimeAsDWORD();

         totalTime += timeTaken;

         #if JETBYTE_TEST_SHOW_INDIVIDUAL_TIMES
         OutputEx(T::shortName + ToString(timeTaken) + _T("ms - HandleTimeouts (100,000 timers)"));
         #endif
      }

      for (size_t i = 0; i < s_numHandles; ++i)
      {
         timerQueue.DestroyTimer(handles[i]);
      }
   }

   OutputEx(T::shortName + ToString(totalTime/numRuns) + _T("ms - HandleTimeouts (100,000 timers - average of ") + ToString(numRuns) + _T(" runs)"));

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::PerfTestBeginTimeoutHandling()
{
   Mock::CMockTimerQueueMonitor monitor;

   monitor.logMessages = false;

   P tickProvider;

   tickProvider.logMessages = false;

   Milliseconds now = 0;

   Milliseconds totalTime = 0;

   const size_t numRuns = JETBYTE_PERF_NUM_TEST_RUNS;

   for (size_t y = 0; y < numRuns; ++y)
   {
      Q timerQueue(monitor, tickProvider);

      Mock::CLoggingCallbackTimer timer;

      timer.logMessage = false;

      typedef std::vector<IQueueTimers::Handle> Handles;

      Handles handles;

      static const size_t s_numHandles = 100000;

      handles.resize(s_numHandles);

      for (size_t i = 0; i < s_numHandles; ++i)
      {
         handles[i] = timerQueue.CreateTimer();

         timerQueue.SetTimer(handles[i], timer, static_cast<Milliseconds>(i % 4000), 0);
      }

      {
         CPerformanceCounter counter(CPerformanceCounter::LockThreadToOneCPU);

         Milliseconds nextTimeout = timerQueue.GetNextTimeout();

         while (nextTimeout != INFINITE)
         {
            now += nextTimeout;

            tickProvider.SetTickCount(now);

            if (timerQueue.BeginTimeoutHandling())
            {
               timerQueue.HandleTimeouts();

               timerQueue.EndTimeoutHandling();
            }

            #if JETBYTE_TEST_SHOW_NUM_TIMER_EVENTS
            OutputEx(ToString(timer.GetNumTimerEvents()));
            #endif

            nextTimeout = timerQueue.GetNextTimeout();
         }

         THROW_ON_FAILURE_EX(s_numHandles == timer.GetNumTimerEvents());

         const DWORD timeTaken = counter.GetElapsedTimeAsDWORD();

         totalTime += timeTaken;

         #if JETBYTE_TEST_SHOW_INDIVIDUAL_TIMES
         OutputEx(T::shortName + ToString(timeTaken) + _T("ms - BeginTimeoutHandling (100,000 timers)"));
         #endif
      }

      for (size_t i = 0; i < s_numHandles; ++i)
      {
         timerQueue.DestroyTimer(handles[i]);
      }
   }

   OutputEx(T::shortName + ToString(totalTime/numRuns) + _T("ms - BeginTimeoutHandling (100,000 timers - average of ") + ToString(numRuns) + _T(" runs)"));

   if (T::handleValidationEnabled && T::monitoringEnabled)
   {
      THROW_ON_FAILURE_EX(true == monitor.NoTimersAreActive());   // If monitoring is enabled, make sure all timers have been cleaned up
   }
}

template <class Q, class T, class P>
IQueueTimers::Handle TCallbackTimerQueueTestBase<Q, T, P>::CreateAndSetTimer(
   P &tickProvider,
   IQueueTimers &timerQueue,
   IQueueTimers::Timer &timer,
   const Milliseconds timeout,
   const IQueueTimers::UserData userData,
   const Milliseconds expectedTickCount)
{
   const IQueueTimers::Handle handle = timerQueue.CreateTimer();

   THROW_ON_FAILURE_EX(IQueueTimers::InvalidHandleValue != handle);

   THROW_ON_FAILURE_EX(false == timerQueue.SetTimer(handle, timer, timeout, userData));

   CheckTickProviderSetTimerResults(tickProvider, expectedTickCount);

   return handle;
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::CheckConstructionResults(
   P &tickProvider,
   const Milliseconds expectedTickCount)
{
   CheckTickProviderResults(T::creationQueriesTicks, tickProvider, expectedTickCount);
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::CheckTickProviderResults(
   const bool callQueriesTickCount,
   P &tickProvider,
   const Milliseconds expectedTickCount)
{
   if (callQueriesTickCount)
   {
      if (tickProvider.logTickCount)
      {
         tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTickCount) + _T("|"));
      }
      else
      {
         tickProvider.CheckResult(_T("|GetTickCount|"));
      }
   }
   else
   {
      tickProvider.CheckNoResults();
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::CheckConstructionResults(
   Mock::CMockTimerQueueMonitor &monitor,
   P &tickProvider,
   const Milliseconds expectedTickCount)
{
   CheckConstructionResults(monitor);

   CheckTickProviderResults(T::creationQueriesTicks, tickProvider, expectedTickCount);
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::CheckConstructionResults(
   Mock::CMockTimerQueueMonitor &monitor)
{
   if (T::monitoringEnabled && T::creationCreatesTimer)
   {
      monitor.CheckResult(_T("|OnTimerCreated|OnTimerSet|"));
   }
   else
   {
      monitor.CheckNoResults();
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::CheckDestructionResults(
   Mock::CMockTimerQueueMonitor &monitor,
   const _tstring &additional)
{
   if (T::monitoringEnabled)
   {
      if (T::creationCreatesTimer)
      {
         monitor.CheckResult(_T("|OnTimerDestroyed: Was Pending|OnTimerDeleted") + additional);
      }
      else
      {
         monitor.CheckResult(additional);
      }
   }
   else
   {
      monitor.CheckNoResults();
   }
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::CheckTickProviderSetTimerResults(
   P &tickProvider,
   const Milliseconds expectedTickCount)
{
   CheckTickProviderResults(T::setQueriesTicks, tickProvider, expectedTickCount);
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::CheckTickProviderFailedSetTimerResults(
   P &tickProvider,
   const Milliseconds expectedTickCount)
{
   CheckTickProviderResults(T::failedSetQueriesTicks, tickProvider, expectedTickCount);
}

template <class Q, class T, class P>
void TCallbackTimerQueueTestBase<Q, T, P>::CheckTickProviderHandleTimeoutsResults(
   const size_t numDifferentTimes,
   P &tickProvider,
   const Milliseconds expectedTickCount,
   const bool moreTimersSet)
{
   if (!T::beginTimeoutHandlesAllInOneCall)
   {
      if (numDifferentTimes)
      {
         const _tstring expectedTickCountAsString = ToString(expectedTickCount);

         _tstring result;

         const size_t numCalls = numDifferentTimes + (moreTimersSet ? 1 : 0);

         for (size_t i = 0; i < numCalls; ++i)
         {
            if (tickProvider.logTickCount)
            {
               result += _T("|GetTickCount: ") + expectedTickCountAsString;
            }
            else
            {
               result += _T("|GetTickCount");
            }
         }

         result += _T("|");

         tickProvider.CheckResult(result);
      }
      else
      {
         tickProvider.CheckNoResults();
      }
   }
   else
   {
      if (numDifferentTimes)
      {
         if (tickProvider.logTickCount)
         {
            tickProvider.CheckResult(_T("|GetTickCount: ") + ToString(expectedTickCount) + _T("|"));
         }
         else
         {
            tickProvider.CheckResult(_T("|GetTickCount|"));
         }
      }
      else
      {
         tickProvider.CheckNoResults();
      }
   }
}

template <class Q, class T, class P>
Milliseconds TCallbackTimerQueueTestBase<Q, T, P>::CalculateExpectedTimeout(
   const Milliseconds timeout,
   const Milliseconds now,
   const Milliseconds timerSetTime)
{
#pragma warning(suppress: 6326)  // Constant constant comparison
   if (T::timerGranularity == 1)
   {
      return timeout - (now - timerSetTime);
   }

   const Milliseconds absoluteTimeout = timerSetTime + timeout;

   const Milliseconds expectedTimeout = ((absoluteTimeout / T::timerGranularity) + 1) * T::timerGranularity;

   if (expectedTimeout < now)
   {
      return 0;
   }

   return expectedTimeout - now;
}

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Test
} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: TCallbackTimerQueueTestBase.h
///////////////////////////////////////////////////////////////////////////////
