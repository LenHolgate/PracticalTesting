///////////////////////////////////////////////////////////////////////////////
// File: CallbackTimerQueueTest.cpp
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

#include "CallbackTimerQueueTest.h"
#include "TCallbackTimerQueueTest.h"

#include "JetByteTools/CoreTools/Mock/MockTickCount64Provider.h"
#include "JetByteTools/CoreTools/Mock/LoggingCallbackTimer.h"
#include "JetByteTools/CoreTools/Mock/MockTimerQueueMonitor.h"

#include "JetByteTools/CoreTools/ToString.h"

#include "JetByteTools/TestTools/TestException.h"
#include "JetByteTools/TestTools/RunTest.h"

#pragma hdrstop

#include "JetByteTools/CoreTools/CallbackTimerQueue.h"

///////////////////////////////////////////////////////////////////////////////
// We need the implementation of the template here so that we can instantiate
// the test versions here in the tests...
///////////////////////////////////////////////////////////////////////////////

#include "JetByteTools/CoreTools/CallbackTimerQueue.cpp"

///////////////////////////////////////////////////////////////////////////////
// Using directives
///////////////////////////////////////////////////////////////////////////////

using JetByteTools::Test::CTestException;
using JetByteTools::Test::CTestMonitor;

using JetByteTools::Core::Mock::CMockTickCount64Provider;
using JetByteTools::Core::Mock::CLoggingCallbackTimer;
using JetByteTools::Core::Mock::CMockTimerQueueMonitor;

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {
namespace Test {

///////////////////////////////////////////////////////////////////////////////
// Template instances with traits that allow us to test the non-default code.
//
// NOTE: Unlike the wheel, the queue production code does not consume a
// beginTimeoutHandlesAllInOneCall trait (TCallbackTimerQueue's
// BeginTimeoutHandling drain behaviour is fixed), so these variants vary
// only the traits the queue actually parameterises on: monitor /
// validateHandles / validateHandlesNoisyFailure / validateHandlesDumpOnFailure /
// catchTimerExceptions / logTimerExceptions.
///////////////////////////////////////////////////////////////////////////////

struct CTestCallbackTimerQueueWithMonitoringTraits
{
   static constexpr bool monitor = true;
   static constexpr bool validateHandles = true;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
};

typedef TCallbackTimerQueue<CTestCallbackTimerQueueWithMonitoringTraits> CTestCallbackTimerQueueWithMonitoring;

struct CTestCallbackTimerQueueNoMonitoringTraits
{
   static constexpr bool monitor = false;
   static constexpr bool validateHandles = true;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
};

typedef TCallbackTimerQueue<CTestCallbackTimerQueueNoMonitoringTraits> CTestCallbackTimerQueueNoMonitoring;

struct CTestCallbackTimerQueueNoValidationTraits
{
   static constexpr bool monitor = true;
   static constexpr bool validateHandles = false;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
};

typedef TCallbackTimerQueue<CTestCallbackTimerQueueNoValidationTraits> CTestCallbackTimerQueueNoValidation;

struct CTestCallbackTimerQueueFullValidationTraits
{
   static constexpr bool monitor = true;
   static constexpr bool validateHandles = true;
   static constexpr bool validateHandlesNoisyFailure = true;
   static constexpr bool validateHandlesDumpOnFailure = true;
};

typedef TCallbackTimerQueue<CTestCallbackTimerQueueFullValidationTraits> CTestCallbackTimerQueueFullValidation;

struct CTestCallbackTimerQueueNoValidationNoMonitoringTraits
{
   static constexpr bool monitor = false;
   static constexpr bool validateHandles = false;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
};

typedef TCallbackTimerQueue<CTestCallbackTimerQueueNoValidationNoMonitoringTraits> CTestCallbackTimerQueueNoValidationNoMonitoring;

///////////////////////////////////////////////////////////////////////////////
// CCallbackTimerQueueTest
///////////////////////////////////////////////////////////////////////////////

void CCallbackTimerQueueTest::TestAll(
   CTestMonitor &monitor)
{
   TCallbackTimerQueueTest<CCallbackTimerQueue>::TestAll(monitor, _T("CCallbackTimerQueue"));
   TCallbackTimerQueueTest<CTestCallbackTimerQueueWithMonitoring>::TestAll(monitor, _T("CTestCallbackTimerQueueWithMonitoring"));
   TCallbackTimerQueueTest<CTestCallbackTimerQueueNoMonitoring>::TestAll(monitor, _T("CTestCallbackTimerQueueNoMonitoring"));
   TCallbackTimerQueueTest<CTestCallbackTimerQueueNoValidation>::TestAll(monitor, _T("CTestCallbackTimerQueueNoValidation"));
   TCallbackTimerQueueTest<CTestCallbackTimerQueueFullValidation>::TestAll(monitor, _T("CTestCallbackTimerQueueFullValidation"));
   TCallbackTimerQueueTest<CTestCallbackTimerQueueNoValidationNoMonitoring>::TestAll(monitor, _T("CTestCallbackTimerQueueNoValidationNoMonitoring"));
}

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Test
} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: CallbackTimerQueueTest.cpp
///////////////////////////////////////////////////////////////////////////////

