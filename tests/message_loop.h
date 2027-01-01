// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Boris Miscenco
#pragma once

// Pumps the JUCE message loop on this (the message) thread while `work` runs on
// a thread of its own, as in a host, and returns once `work` has finished.
//
// On macOS JUCE's runDispatchLoop() is [NSApp run], and only a JUCE application
// creates NSApp: in a command-line test it returns at once, so timers never
// fire and callAsync() never lands. JUCE posts its messages to the main run
// loop, so pump that directly there.
//
// Elsewhere: once per MessageManager, as stopDispatchLoop() is final for it.

#include <juce_events/juce_events.h>

#include <functional>
#include <thread>

#if JUCE_MAC
 #include <CoreFoundation/CFRunLoop.h>
 #include <atomic>
#endif

namespace sr::test {

inline void runBesideMessageLoop(const std::function<void()>& work)
{
#if JUCE_MAC
    std::atomic<bool> done { false };
    std::thread th([&] { work(); done = true; });
    while (! done.load())
        CFRunLoopRunInMode(kCFRunLoopDefaultMode, 0.01, true);
#else
    auto* mm = juce::MessageManager::getInstance();
    std::thread th([&] { work(); mm->stopDispatchLoop(); });
    mm->runDispatchLoop();
#endif
    th.join();
}

} // namespace sr::test
