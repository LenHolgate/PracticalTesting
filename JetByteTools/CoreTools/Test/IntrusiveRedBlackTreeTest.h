#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: IntrusiveRedBlackTreeTest.h
///////////////////////////////////////////////////////////////////////////////
//
// The code in this file is released under the The MIT License (MIT)
//
// Copyright (c) 2014 JetByte Limited.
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
// CIntrusiveRedBlackTreeTest
///////////////////////////////////////////////////////////////////////////////

/// \test
///
/// \note Configuration: Behaviour is controlled by compile-time macros
/// (JETBYTE_CORE_INTRUSIVE_MULTI_MAP_VALIDATE_ON_EVERY_OPERATION,
/// ..._INTERNAL_STATE_FAILURE_EXCEPTIONS, ..._ENABLE_ITERATOR_VALIDATION, etc.).
/// Iterator-invalidation and exception-throwing tests are gated on these macros;
/// the test suite assumes the default configuration. Coverage is
/// configuration-dependent - see the test report for which macros each test
/// requires.
///
/// \ingroup Containers

class CIntrusiveRedBlackTreeTest
{
   public :

      static void TestAll(
         JetByteTools::Test::CTestMonitor &monitor);

      static void TestConstruct();
      static void TestInsert();
      static void TestInsertWithExplicitKey();
      static void TestInsertWithIncorrectExplicitKey();
      static void TestInsertDuplicate();
      static void TestFind();
      static void TestLowerBound();
      static void TestLowerBoundAgain();
      static void TestUpperBound();
      static void TestBigInsertInOrder();
      static void TestBigInsertReverseOrder();
      static void TestDestructDoesNotHarmNodes();
      static void TestRemove();
      static void TestRemoveNodeNotPresent();
      static void TestForwardIterate();
      static void TestRBegin();
      static void TestReverseIterate();
      static void TestClear();
      static void TestClearWithCallback();
      static void TestFastClear();
      static void TestFastClearWithCallback();
      static void TestFastAndDirtyClear();
      static void TestFastAndDirtyClearWithCallback();
};

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core::Test
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Test
} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: IntrusiveRedBlackTreeTest.h
///////////////////////////////////////////////////////////////////////////////
