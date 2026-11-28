#define UNICODE
#define _UNICODE
#include <windows.h>
#include <shellapi.h>
#include <string>

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    wchar_t modulePath[32768] = {};
    const DWORD length = GetModuleFileNameW(NULL, modulePath, _countof(modulePath));
    if (!length || length >= _countof(modulePath)) return 1;
    std::wstring directory(modulePath, length);
    const size_t separator = directory.find_last_of(L"\\/");
    if (separator == std::wstring::npos) return 1;
    directory.resize(separator);
    const std::wstring executable = directory + L"\\TPFanControl.exe";
    const HINSTANCE result = ShellExecuteW(NULL, L"runas", executable.c_str(), NULL,
                                          directory.c_str(), SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) <= 32) {
        if (GetLastError() != ERROR_CANCELLED)
            MessageBoxW(NULL, L"TPFanControl could not be started. Open it from the Start menu to check the installation.",
                        L"TPFanControl Preview", MB_OK | MB_ICONERROR);
        return 1;
    }
    return 0;
}
