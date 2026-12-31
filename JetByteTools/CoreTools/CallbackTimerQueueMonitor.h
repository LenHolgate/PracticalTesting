#pragma once
///////////////////////////////////////////////////////////////////////////////
// File: CallbackTimerQueueMonitor.h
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

#include "IMonitorCallbackTimerQueue.h"

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

namespace JetByteTools {
namespace Core {

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerQueueMonitorImpl<Enabled>
//
// Dispatches on a bool. When Enabled == true the type holds a reference to the
// monitor and forwards every call to it. When Enabled == false the type is
// EMPTY: no monitor reference is stored and every method is a compile-time
// no-op. This is what allows TCallbackTimerQueue to completely remove the
// monitor reference (and the cost of the virtual dispatch) when monitoring is
// disabled via the traits.
///////////////////////////////////////////////////////////////////////////////

template <bool Enabled>
struct TCallbackTimerQueueMonitorImpl;

template <>
struct TCallbackTimerQueueMonitorImpl<true>
{
   IMonitorCallbackTimerQueue &m_monitor;

   explicit TCallbackTimerQueueMonitorImpl(
      IMonitorCallbackTimerQueue &monitor)
      :  m_monitor(monitor)
   {
   }

   void OnTimerCreated() { m_monitor.OnTimerCreated(); }

   void OnOneOffTimerSet() { m_monitor.OnOneOffTimerSet(); }

   void OnTimerSet(
      const bool wasPending) { m_monitor.OnTimerSet(wasPending); }

   void OnTimerUpdated(
      const bool wasPending,
      const bool wasUpdated) { m_monitor.OnTimerUpdated(wasPending, wasUpdated); }

   void OnTimer() { m_monitor.OnTimer(); }

   void OnTimerCancelled(
      const bool wasPending) { m_monitor.OnTimerCancelled(wasPending); }

   void OnTimerDestroyed(
      const bool wasPending) { m_monitor.OnTimerDestroyed(wasPending); }

   void OnTimerDeleted() { m_monitor.OnTimerDeleted(); }
};

template <>
struct TCallbackTimerQueueMonitorImpl<false>
{
   // Intentionally empty: when monitoring is disabled via the traits, no
   // monitor reference is stored in the TCallbackTimerQueue instance.

   explicit TCallbackTimerQueueMonitorImpl(
      IMonitorCallbackTimerQueue & /*monitor*/)
   {
   }

   void OnTimerCreated() {}

   void OnOneOffTimerSet() {}

   void OnTimerSet(
      const bool /*wasPending*/) {}

   void OnTimerUpdated(
      const bool /*wasPending*/,
      const bool /*wasUpdated*/) {}

   void OnTimer() {}

   void OnTimerCancelled(
      const bool /*wasPending*/) {}

   void OnTimerDestroyed(
      const bool /*wasPending*/) {}

   void OnTimerDeleted() {}
};

///////////////////////////////////////////////////////////////////////////////
// TCallbackTimerQueueMonitor<traits>
//
// The traits-facing wrapper used by TCallbackTimerQueue. Selects the enabled
// or disabled implementation based on traits::monitor. Because the disabled
// implementation (TCallbackTimerQueueMonitorImpl<false>) is empty, a
// TCallbackTimerQueue instantiated with monitoring-disabled traits stores no
// monitor reference at all.
//
// This works for ANY traits type that provides a 'static constexpr bool
// monitor' member - no per-traits specialisation is required.
///////////////////////////////////////////////////////////////////////////////

template <typename traits>
struct TCallbackTimerQueueMonitor : TCallbackTimerQueueMonitorImpl<traits::monitor>
{
   explicit TCallbackTimerQueueMonitor(
      IMonitorCallbackTimerQueue &monitor)
      :  TCallbackTimerQueueMonitorImpl<traits::monitor>(monitor)
   {
   }
};

///////////////////////////////////////////////////////////////////////////////
// Namespace: JetByteTools::Core
///////////////////////////////////////////////////////////////////////////////

} // End of namespace Core
} // End of namespace JetByteTools

///////////////////////////////////////////////////////////////////////////////
// End of file: CallbackTimerQueueMonitor.h
///////////////////////////////////////////////////////////////////////////////
