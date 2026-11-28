// Exercise the actual tray presentation class, without starting TPFC.
#include "../fancontrol/_prec.h"
#include "../fancontrol/TaskbarTextIcon.h"
#include <cstdio>

class TrayProbe : public CTaskbarTextIcon {
public:
    TrayProbe() : CTaskbarTextIcon(GetModuleHandle(NULL), NULL, WM_APP+1, 0, "42", "17", 10, 11, "first") {}
    HICON current() const { return m_pSystray ? m_pSystray->GetIcon() : NULL; }
    const char* tip() const { return m_pSystray ? m_pSystray->GetTooltipText() : NULL; }
};

int main() {
    TrayProbe probe;
    const HICON original=probe.current();
    if (!original) { std::fprintf(stderr,"Initial tray icon unavailable\n"); return 1; }
    // Only the tooltip changes: the rendered image should be reused.
    probe.ChangeText("42","17",10,11,"new tip");
    if (!probe.tip() || strcmp(probe.tip(),"new tip")!=0) {
        std::fprintf(stderr,"Tooltip did not update\n"); return 2;
    }
    if (probe.current()!=original) {
        std::fprintf(stderr,"Unchanged visual content recreated its icon\n"); return 3;
    }
    // A visual change must invalidate the cached render.
    probe.ChangeText("43","17",10,11,"new tip");
    if (!probe.current() || probe.current()==original) {
        std::fprintf(stderr,"Changed text did not create a new icon\n"); return 4;
    }
    const HICON changed=probe.current();
    probe.ChangeText("43","17",11,11,"new tip");
    if (!probe.current() || probe.current()==changed) {
        std::fprintf(stderr,"Changed colour did not create a new icon\n"); return 5;
    }
    return 0;
}
