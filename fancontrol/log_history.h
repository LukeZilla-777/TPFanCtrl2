#pragma once
#include <stddef.h>
#include <string.h>
#include <stdio.h>

// Return the start of the last maxLines logical lines, including a partial tail.
inline size_t RecentLogOffset(const char* text, size_t maxLines) {
    if (!text) return 0;
    const size_t length = strlen(text);
    if (!maxLines) return length;
    size_t lines = (length && text[length - 1] != '\n') ? 1 : 0;
    for (size_t i = length; i > 0; --i) {
        if (text[i - 1] == '\n' && ++lines > maxLines) return i;
    }
    return 0;
}

// Keep the newest complete entries when appending to a bounded display buffer.
inline bool AppendRecentLog(char* history, size_t capacity, const char* line, size_t maxLines) {
    if (!history || !capacity || !line) return false;
    const char* end = static_cast<const char*>(memchr(history, '\0', capacity));
    if (!end) return false;
    const size_t oldLength = static_cast<size_t>(end - history);
    const size_t addedLength = strlen(line);
    if (addedLength >= capacity) return false;
    const size_t available = capacity - 1 - addedLength;
    size_t start = 0;
    while (oldLength - start > available) {
        const char* next = static_cast<const char*>(memchr(history + start, '\n', oldLength - start));
        start = next ? static_cast<size_t>(next - history) + 1 : oldLength;
    }
    memmove(history, history + start, oldLength - start + 1);
    memcpy(history + oldLength - start, line, addedLength + 1);
    start = RecentLogOffset(history, maxLines);
    if (start) memmove(history, history + start, strlen(history + start) + 1);
    return true;
}

// Never write a partial CSV row; preserve the existing separators and CRLF.
template<size_t N>
inline bool FormatCsvLogRow(char (&output)[N], const char* timestamp, const char* text) {
    static_assert(N > 0, "nonempty output buffer required");
    int n;
    if (!text || !*text) n = snprintf(output, N, "\r\n");
    else if (timestamp) n = snprintf(output, N, "%s; %s\r\n", timestamp, text);
    else n = snprintf(output, N, "%s\r\n", text);
    if (n < 0 || static_cast<size_t>(n) >= N) {
        output[0] = '\0';
        return false;
    }
    return true;
}
