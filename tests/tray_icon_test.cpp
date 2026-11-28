// Isolated Win32 UI test: no TPFC application, drivers or hardware commands.
#include <windows.h>
#include <cstdio>
#include "../fancontrol/dynamicicon.h"

static bool exercise(int count) {
    for (int i = 0; i < count; ++i) {
        CDynamicIcon icon(i % 2 ? "42" : nullptr, i % 3 ? "17" : nullptr, 10 + i % 5, 11);
        if (!icon.GetHIcon()) return false;
    }
    return true;
}

int main() {
    if (!exercise(32)) {
        std::fprintf(stderr, "Warmup icon creation failed\n");
        return 1;
    }
    HANDLE process = GetCurrentProcess();
    DWORD before = GetGuiResources(process, GR_GDIOBJECTS);
    DWORD userBefore = GetGuiResources(process, GR_USEROBJECTS);
    if (!exercise(1000)) {
        std::fprintf(stderr, "Icon creation failed during repeated rendering\n");
        return 2;
    }
    DWORD after = GetGuiResources(process, GR_GDIOBJECTS);
    DWORD userAfter = GetGuiResources(process, GR_USEROBJECTS);
    std::printf("GDI: %lu -> %lu; USER: %lu -> %lu\n", before, after, userBefore, userAfter);
    // Small fixed tolerance for lazy initialization after warmup.
    if (after > before + 4 || userAfter > userBefore + 4) return 3;
    return 0;
}
