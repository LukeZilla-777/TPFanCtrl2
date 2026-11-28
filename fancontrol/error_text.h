#pragma once
#include <windows.h>
#include <stdio.h>
#include <string.h>

// Keep error reporting bounded and independent of heap allocations.
inline void FormatErrorText(DWORD code, const char* description, char (&output)[1024]) {
    char systemText[512] = {};
    DWORD n = FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
        NULL, code, 0, systemText, static_cast<DWORD>(sizeof(systemText)), NULL);
    const char* message = n ? systemText : "System message unavailable";
    output[0] = '\0';
    int written = sprintf_s(output, sizeof(output), "%.256s, error code %lu: %.511s",
        description ? description : "Error", static_cast<unsigned long>(code), message);
    if (written < 0) strcpy_s(output, sizeof(output), "Unable to format Windows error");
    output[sizeof(output) - 1] = '\0';
}
