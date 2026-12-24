#pragma once
#include <cstdint>

namespace qt::crosshair
{
    // Quantum Theory's main loop, once a frame: a changed crosshair size shows at once.
    void OnFrame(uint8_t* base);
}
