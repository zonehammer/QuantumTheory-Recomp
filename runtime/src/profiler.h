// Sampling profiler (Windows; no-op elsewhere). See profiler.cpp.
#pragma once

namespace qt::profiler
{
    void Start(double seconds);     // 0 = until Toggle()
    void Toggle();                  // F10
    void StartFromEnv();            // QT_PROFILE=<seconds>[,<delay>]
}
