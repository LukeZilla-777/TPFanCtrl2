// Exercises FANCONTROL's real constructor and ReadConfig without a driver or
// message loop. Any attempted port access terminates the test immediately.
#include "../fancontrol/_prec.h"
#include "../fancontrol/fancontrol.h"
#include "../fancontrol/TVicPort.h"
#include <cstdio>
#include <cstring>

HINSTANCE hInstApp = NULL, hInstRes = NULL;
extern "C" UCHAR VICFN ReadPort(USHORT) { ExitProcess(99); return 0; }
extern "C" void VICFN WritePort(USHORT, UCHAR) { ExitProcess(99); }

class ConfigProbe : public FANCONTROL {
public:
    ConfigProbe() : FANCONTROL(NULL) {}
    int active() const { return ActiveMode; }
    int temp(int i) const { return SmartLevels[i].temp; }
    int fan(int i) const { return SmartLevels[i].fan; }
    int up(int i) const { return SmartLevels[i].hystUp; }
    int down(int i) const { return SmartLevels[i].hystDown; }
    int temp1(int i) const { return SmartLevels1[i].temp1; }
    int temp2(int i) const { return SmartLevels2[i].temp2; }
    void hotkey(int id) { WindowProc(NULL, WM_HOTKEY, id, 0); }
    void menu(int id) { WindowProc(NULL, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), 0); }
};

static int failure(const char* message) { std::fprintf(stderr, "%s\n", message); return 1; }
#define CHECK(c) do { if (!(c)) return failure(#c); } while (0)

int main(int argc, char** argv) {
    if (argc != 2) return failure("expected scenario");
    char original[MAX_PATH], temp[MAX_PATH], unique[MAX_PATH];
    CHECK(GetCurrentDirectoryA(MAX_PATH, original));
    CHECK(GetTempPathA(MAX_PATH, temp));
    CHECK(GetTempFileNameA(temp, "tpf", 0, unique));
    CHECK(DeleteFileA(unique));
    CHECK(CreateDirectoryA(unique, NULL));
    CHECK(SetCurrentDirectoryA(unique));
    FILE* file = NULL;
    CHECK(fopen_s(&file, "TPFanControl.ini", "w") == 0 && file);
    std::fputs("Active=2\nMinimizeToSysTray=0\nNoWaitMessage=1\n", file);
    if (!std::strcmp(argv[1], "valid")) {
        std::fputs("Level=45 1 3 4\nLevel=70 7\nLevel2=50 2 5 6\n", file);
    } else if (!std::strcmp(argv[1], "malformed")) {
        std::fputs("Level=45 1 3 4\nLevel=60 nope\n", file);
    } else if (!std::strcmp(argv[1], "sentinel")) {
        std::fputs("Level=-1 7\n", file);
    } else if (!std::strcmp(argv[1], "limit")) {
        for (int i = 0; i < 31; ++i) std::fprintf(file, "Level=%d 7\n", 40 + i);
    } else if (!std::strcmp(argv[1], "overflow")) {
        for (int i = 0; i < 32; ++i) std::fprintf(file, "Level=%d 7\n", 40 + i);
    } else if (!std::strcmp(argv[1], "overflow2")) {
        std::fputs("Level=45 1\n", file);
        for (int i = 0; i < 32; ++i) std::fprintf(file, "Level2=%d 7\n", 40 + i);
    } else return failure("unknown scenario");
    CHECK(std::fclose(file) == 0);
    // The instance is intentionally not deleted: the process exits without a
    // message loop, so no posted control messages or timers can run.
    ConfigProbe* p = new ConfigProbe();
    if (!std::strcmp(argv[1], "valid")) {
        CHECK(p->active() == 2);
        CHECK(p->temp(0) == 45 && p->fan(0) == 1 && p->up(0) == 3 && p->down(0) == 4);
        CHECK(p->temp(1) == 70 && p->up(1) == 0 && p->down(1) == 0);
        CHECK(p->temp(2) == -1 && p->temp1(2) == -1 && p->temp2(1) == -1);
        p->hotkey(5);
        CHECK(p->temp(0) == 50 && p->fan(0) == 2 && p->up(0) == 5 && p->down(0) == 6);
        p->hotkey(4);
        CHECK(p->temp(0) == 45 && p->fan(0) == 1 && p->up(0) == 3 && p->down(0) == 4);
        p->hotkey(9);
        CHECK(p->temp(0) == 50 && p->up(0) == 5 && p->down(0) == 6);
        p->hotkey(9);
        CHECK(p->temp(0) == 45 && p->up(0) == 3 && p->down(0) == 4);
        p->menu(5004);
        CHECK(p->temp(0) == 50 && p->up(0) == 5 && p->down(0) == 6);
        p->menu(5003);
        CHECK(p->temp(0) == 45 && p->up(0) == 3 && p->down(0) == 4);
    } else if (!std::strcmp(argv[1], "limit")) {
        CHECK(p->active() == 2 && p->temp(30) == 70 && p->temp(31) == -1);
    } else {
        CHECK(p->active() == 0);
        CHECK(p->temp(0) == 50 && p->temp1(0) == 50 && p->temp2(0) == 0);
        CHECK(p->temp(5) == -1 && p->temp1(5) == -1 && p->temp2(5) == -1);
    }
    CHECK(DeleteFileA("TPFanControl.ini"));
    CHECK(SetCurrentDirectoryA(original));
    CHECK(RemoveDirectoryA(unique));
    std::printf("Configuration scenario %s passed without hardware access\n", argv[1]);
    return 0;
}
