#pragma once
#include <stddef.h>
#include <string.h>

// Return the start of the last maxLines newline-terminated log lines.
inline size_t RecentLogOffset(const char* text, size_t maxLines) {
    if (!text) return 0;
    const size_t length = strlen(text);
    if (!maxLines) return length;
    size_t lines = 0;
    for (size_t i = length; i > 0; --i) {
        if (text[i - 1] == '\n' && ++lines > maxLines) return i;
    }
    return 0;
}
