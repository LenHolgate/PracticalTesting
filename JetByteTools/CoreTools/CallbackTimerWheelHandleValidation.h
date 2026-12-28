#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: CallbackTimerWheelHandleValidation.h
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

#include "IntrusiveSet.h"
#include "IQueueTimers.h"
#include "DebugTrace.h"
#include "CrashDumpGenerator.h"
#include "Exception.h"

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerWheelHandleValidationImpl<Enabled>
//
// Dispatches on a bool. When Enabled == true the type holds a TIntrusiveSet of
// active timer handles and forwards every operation to it. When Enabled == false
// the type is EMPTY: no set is stored and every method is a compile-time no-op.
// This is what allows TCallbackTimerWheel to completely remove the handle set
// (and the cost of the O(log n) insert/erase/find) when handle validation is
// disabled via the traits.
///////////////////////////////////////////////////////////////////////////////

template <bool Enabled, typename traits, typename TimerData>
struct TCallbackTimerWheelHandleValidationImpl;

template <typename traits, typename TimerData>
struct TCallbackTimerWheelHandleValidationImpl<true, traits, TimerData>
{
   TCallbackTimerWheelHandleValidationImpl() = default;

   typedef TIntrusiveSet<TimerData> ActiveHandles;

   ActiveHandles m_activeHandles;

   using ClearCallback = std::function<void(TimerData *)>;

   void ClearActiveHandles(
      const ClearCallback &clearCallback)
   {
      // MUST use Erase as we delete the node and Fast/FastAndDirty both require the nodes
      // to continue to exist so that the iteration can continue.

      m_activeHandles.Clear(ActiveHandles::ClearFlags::Erase, clearCallback);
   }

   void AddActiveHandle(
      const TimerData &data)
   {
      if (!m_activeHandles.Insert(&data).second)
      {
         const _tstring errorMessage = _T("Timer handle: ") + ToString(reinterpret_cast<IQueueTimers::Handle>(&data)) + _T(" is already in the handle map");

         if constexpr (traits::validateHandlesNoisyFailure)
         {
            OutputEx(_T("TCallbackTimerWheelHandleValidationImpl<>::AddActiveHandle() - ") + errorMessage);
         }

         if constexpr (traits::validateHandlesDumpOnFailure)
         {
            CCrashDumpGenerator::GenerateDumpHere(_T("TimerWheelDuplicateHandleInsert"), CCrashDumpGenerator::PerDumpTypeMaxDumpLimits);
         }

         throw CException(
            _T("TCallbackTimerWheelHandleValidationImpl<>::AddActiveHandle()"),
            errorMessage);
      }
   }

   void ValidateHandle(
      const TimerData &data) const
   {
      if (m_activeHandles.Find(&data) == m_activeHandles.End())
      {
         const _tstring errorMessage = _T("Invalid timer handle: ") + ToString(reinterpret_cast<IQueueTimers::Handle>(&data));

         if constexpr (traits::validateHandlesNoisyFailure)
         {
            OutputEx(_T("TCallbackTimerWheelHandleValidationImpl<>::ValidateHandle() - ") + errorMessage);
         }

         if constexpr (traits::validateHandlesDumpOnFailure)
         {
            CCrashDumpGenerator::GenerateDumpHere(_T("TimerWheelInvalidHandle"), CCrashDumpGenerator::PerDumpTypeMaxDumpLimits);
         }

         throw CException(
            _T("TCallbackTimerWheelHandleValidationImpl<>::ValidateHandle()"),
            errorMessage);
      }
   }

   void RemoveActiveHandle(
      const TimerData &data,
      const bool throwOnFailure)
   {
      if (!m_activeHandles.Erase(&data))
      {
         if constexpr (traits::validateHandlesNoisyFailure)
         {
            OutputEx(_T("TCallbackTimerWheelHandleValidationImpl<>::RemoveActiveHandle() - Invalid handle"));
         }

         if constexpr (traits::validateHandlesDumpOnFailure)
         {
            CCrashDumpGenerator::GenerateDumpHere(_T("TimerWheelDeleteInvalidHandle"), CCrashDumpGenerator::PerDumpTypeMaxDumpLimits);
         }

         if (throwOnFailure)
         {
            throw CException(
               _T("TCallbackTimerWheelHandleValidationImpl<>::RemoveActiveHandle()"),
               _T("Invalid handle"));
         }
      }
   }
};

template <typename traits, typename TimerData>
struct TCallbackTimerWheelHandleValidationImpl<false, traits, TimerData>
{
   // Intentionally empty: when handle validation is disabled via the traits, no
   // handle set is stored in the TCallbackTimerWheel instance. Each method
   // returns the value the enabled path returns on success, so call sites behave
   // identically whether validation is enabled or not.

   TCallbackTimerWheelHandleValidationImpl() = default;

   using ClearCallback = std::function<void(TimerData *)>;

   void ClearActiveHandles(
      const ClearCallback & /*clearCallback*/) {}

   void AddActiveHandle(
      const TimerData & /*data*/) {}

   void ValidateHandle(
      const TimerData & /*data*/) const {}

   void RemoveActiveHandle(
      const TimerData & /*handle*/,
      const bool /*throwOnFailure*/) { }
};

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerWheelHandleValidation<traits>
//
// The traits-facing wrapper used by TCallbackTimerWheel. Selects the enabled
// or disabled implementation based on traits::validateHandles. Because the
// disabled implementation (TCallbackTimerWheelHandleValidationImpl<false>) is
// empty, a TCallbackTimerWheel instantiated with validation-disabled traits
// stores no handle set at all.
//
// This works for ANY traits type that provides a 'static constexpr bool
// validateHandles' member - no per-traits specialisation is required.
///////////////////////////////////////////////////////////////////////////////

template <typename traits, typename TimerData>
struct TCallbackTimerWheelHandleValidation : TCallbackTimerWheelHandleValidationImpl<traits::validateHandles, traits, TimerData>
{
   TCallbackTimerWheelHandleValidation()
      :  TCallbackTimerWheelHandleValidationImpl<traits::validateHandles, traits, TimerData>()
   {
   }
};

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: CallbackTimerWheelHandleValidation.h
///////////////////////////////////////////////////////////////////////////////