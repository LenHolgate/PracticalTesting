///////////////////////////////////////////////////////////////////////////////
// File: CallbackTimerWheelTest.cpp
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

#include "CallbackTimerWheelTest.h"
#include "TCallbackTimerWheelTest.h"

#pragma hdrstop

#include "JetByteTools/CoreTools/CallbackTimerWheel.h"

///////////////////////////////////////////////////////////////////////////////
// We need the implementation of the template here so that we can instantiate
// the test versions here in the tests...
///////////////////////////////////////////////////////////////////////////////

#include "JetByteTools/CoreTools/CallbackTimerWheel.cpp"

///////////////////////////////////////////////////////////////////////////////
// Using directives
///////////////////////////////////////////////////////////////////////////////

using JetByteTools::Test::CTestMonitor;

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {
namespace Test {

///////////////////////////////////////////////////////////////////////////////
// Template instances with traits that allow us to test the non-default code
///////////////////////////////////////////////////////////////////////////////

struct CTestCallbackTimerWheelWithMonitoringTraits
{
   static constexpr bool monitor = true;
   static constexpr bool validateHandles = true;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
   static constexpr bool beginTimeoutHandlesAllInOneCall = false;
};

typedef TCallbackTimerWheel<CTestCallbackTimerWheelWithMonitoringTraits> CTestCallbackTimerWheelWithMonitoring;

struct CTestCallbackTimerWheelNoMonitoringTraits
{
   static constexpr bool monitor = false;
   static constexpr bool validateHandles = true;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
   static constexpr bool beginTimeoutHandlesAllInOneCall = false;
};

typedef TCallbackTimerWheel<CTestCallbackTimerWheelNoMonitoringTraits> CTestCallbackTimerWheelNoMonitoring;

struct CTestCallbackTimerWheelNoValidationTraits
{
   static constexpr bool monitor = true;
   static constexpr bool validateHandles = false;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
   static constexpr bool beginTimeoutHandlesAllInOneCall = false;
};

typedef TCallbackTimerWheel<CTestCallbackTimerWheelNoValidationTraits> CTestCallbackTimerWheelNoValidation;

struct CTestCallbackTimerWheelFullValidationTraits
{
   static constexpr bool monitor = true;
   static constexpr bool validateHandles = true;
   static constexpr bool validateHandlesNoisyFailure = true;
   static constexpr bool validateHandlesDumpOnFailure = true;
   static constexpr bool beginTimeoutHandlesAllInOneCall = false;
};

typedef TCallbackTimerWheel<CTestCallbackTimerWheelFullValidationTraits> CTestCallbackTimerWheelFullValidation;

struct CTestCallbackTimerWheelHandleAllTimersInBeginTimeoutHandlingTraits
{
   static constexpr bool monitor = true;
   static constexpr bool validateHandles = false;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
   static constexpr bool beginTimeoutHandlesAllInOneCall = false;
};

typedef TCallbackTimerWheel<CTestCallbackTimerWheelHandleAllTimersInBeginTimeoutHandlingTraits> CTestCallbackTimerWheelHandleAllTimersInBeginTimeoutHandling;

struct CTestCallbackTimerWheelNoValidationNoMonitoringTraits
{
   static constexpr bool monitor = false;
   static constexpr bool validateHandles = false;
   static constexpr bool validateHandlesNoisyFailure = false;
   static constexpr bool validateHandlesDumpOnFailure = false;
   static constexpr bool beginTimeoutHandlesAllInOneCall = false;
};

typedef TCallbackTimerWheel<CTestCallbackTimerWheelNoValidationNoMonitoringTraits> CTestCallbackTimerWheelNoValidationNoMonitoring;

///////////////////////////////////////////////////////////////////////////////
// CCallbackTimerWheelTest
///////////////////////////////////////////////////////////////////////////////

void CCallbackTimerWheelTest::TestAll(
   CTestMonitor &monitor)
{
   TCallbackTimerWheelTest<CCallbackTimerWheel>::TestAll(monitor, _T("CCallbackTimerWheel"));
   TCallbackTimerWheelTest<CTestCallbackTimerWheelWithMonitoring>::TestAll(monitor, _T("CTestCallbackTimerWheelWithMonitoring"));
   TCallbackTimerWheelTest<CTestCallbackTimerWheelNoMonitoring>::TestAll(monitor, _T("CTestCallbackTimerWheelNoMonitoring"));
   TCallbackTimerWheelTest<CTestCallbackTimerWheelNoValidation>::TestAll(monitor, _T("CTestCallbackTimerWheelNoValidation"));
   TCallbackTimerWheelTest<CTestCallbackTimerWheelFullValidation>::TestAll(monitor, _T("CTestCallbackTimerWheelFullValidation"));
   TCallbackTimerWheelTest<CTestCallbackTimerWheelNoValidationNoMonitoring>::TestAll(monitor, _T("CTestCallbackTimerWheelNoValidationNoMonitoring"));
   TCallbackTimerWheelTest<CTestCallbackTimerWheelHandleAllTimersInBeginTimeoutHandling>::TestAll(monitor, _T("CTestCallbackTimerWheelHandleAllTimersInBeginTimeoutHandling"));
}

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Test
} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: CallbackTimerWheelTest.cpp
///////////////////////////////////////////////////////////////////////////////

