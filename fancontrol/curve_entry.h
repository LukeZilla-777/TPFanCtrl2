#pragma once
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>

struct CurveEntry { int temp, fan, hystUp, hystDown; };

// Accept two to four decimal values and the INI file's trailing // comment.
// Parse into a temporary value so an invalid line cannot partially change a curve.
inline bool parse_curve_entry(const char* input, CurveEntry& out) {
    if (!input) return false;
    int values[4] = {0, 0, 0, 0};
    int count = 0;
    const char* p = input;
    while (true) {
        while (isspace(static_cast<unsigned char>(*p))) ++p;
        if (*p == '\0' || (p[0] == '/' && p[1] == '/')) break;
        if (count == 4) return false;
        errno = 0;
        char* end = 0;
        long value = strtol(p, &end, 10);
        if (p == end || errno == ERANGE || value < INT_MIN || value > INT_MAX) return false;
        if (*end && !isspace(static_cast<unsigned char>(*end)) && !(end[0] == '/' && end[1] == '/')) return false;
        values[count++] = static_cast<int>(value);
        p = end;
    }
    if (count < 2 || values[0] == -1 || values[2] < 0 || values[3] < 0) return false;
    if (static_cast<int64_t>(values[0]) + values[2] > INT_MAX ||
        static_cast<int64_t>(values[0]) - values[3] < INT_MIN) return false;
    CurveEntry parsed = {values[0], values[1], values[2], values[3]};
    out = parsed;
    return true;
}
