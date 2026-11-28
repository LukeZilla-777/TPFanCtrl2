// Isolated error formatting: no service, driver or hardware operations.
#include "../fancontrol/error_text.h"
#include <cstring>
#include <cstdio>
int main() {
    char text[1024];
    FormatErrorText(ERROR_ACCESS_DENIED, "Example", text);
    if (!strstr(text,"Example") || !strstr(text,"error code 5:")) return 1;
    FormatErrorText(0xffffffffUL, nullptr, text);
    if (!strstr(text,"error code 4294967295:") || !strstr(text,"System message unavailable")) return 2;
    char longLabel[4096];
    memset(longLabel,'x',sizeof(longLabel)-1);
    longLabel[sizeof(longLabel)-1]='\0';
    FormatErrorText(ERROR_ACCESS_DENIED,longLabel,text);
    if (!strstr(text,"error code 5:") || strlen(text)>=sizeof(text)) return 3;
    puts("Error message formatting tests passed");
    return 0;
}
