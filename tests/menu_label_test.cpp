#include <cstring>
#include <cstdio>
#include "../fancontrol/menu_label.h"

int main() {
    char dest[128];
    memset(dest, '!', sizeof(dest));
    CopyMenuLabel(dest, 32, "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/");
    if (dest[31] != '\0' || dest[32] != '!') return 1;
    CopyMenuLabel(dest, 32, "A\tB\r\nC/ignored");
    if (strcmp(dest, "ABC")) return 2;
    CopyMenuLabel(dest, 32, "Label without delimiter");
    if (strcmp(dest, "Label without delimiter")) return 3;
    CopyMenuLabel(dest, 1, "long");
    if (dest[0] != '\0') return 4;
    CopyMenuLabel(dest, 32, nullptr);
    if (dest[0] != '\0') return 5;
    dest[0] = '!';
    CopyMenuLabel(dest, 0, "x");
    if (dest[0] != '!') return 6;
    puts("Menu label bounds and delimiter tests passed");
    return 0;
}
