#pragma once
#include <stdint.h>

inline bool startup_delay_allowed(uint64_t uptime_ms, int window_seconds) {
    return window_seconds > 0 && uptime_ms / 1000 <= static_cast<uint64_t>(window_seconds);
}

inline uint64_t startup_delay_remaining(uint64_t start_ms, uint64_t now_ms, int delay_seconds) {
    if (delay_seconds <= 0) return 0;
    const uint64_t duration = static_cast<uint64_t>(delay_seconds) * 1000;
    const uint64_t elapsed = now_ms >= start_ms ? now_ms - start_ms : 0;
    return elapsed >= duration ? 0 : duration - elapsed;
}
