#include "../fancontrol/log_history.h"
#include <cstring>
#include <cstdio>
#include <string>
int main() {
    if (RecentLogOffset("",100) != 0) return 1;
    if (RecentLogOffset("one\n",100) != 0) return 2;
    if (strcmp("one\ntwo\nthree\n" + RecentLogOffset("one\ntwo\nthree\n",2),"two\nthree\n")) return 3;
    if (RecentLogOffset("abc",0)!=3 || RecentLogOffset(nullptr,100)!=0) return 4;
    std::string text;
    for (int i=0;i<101;++i) text += "line\r\n";
    if (RecentLogOffset(text.c_str(),100)!=6) return 5;
    puts("Log history bounds tests passed");
    return 0;
}
