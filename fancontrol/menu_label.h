#pragma once
#include <stddef.h>

// Display labels only: preserve the existing slash/comment and whitespace rules.
inline void CopyMenuLabel(char* dest, size_t capacity, const char* input) {
    if (!dest || capacity == 0) return;
    size_t used = 0;
    if (input) {
        for (; *input && *input != '/' && used < capacity - 1; ++input) {
            if (*input != '\t' && *input != '\r' && *input != '\n')
                dest[used++] = *input;
        }
    }
    dest[used] = '\0';
}
