#include "../fancontrol/log_history.h"
#include <cstring>
#include <cstdio>
#include <string>
int main() {
    if (RecentLogOffset("",100) != 0) return 1;
    if (RecentLogOffset("one\n",100) != 0) return 2;
    const char* full = "one\ntwo\nthree\n";
    if (strcmp(full + RecentLogOffset(full,2),"two\nthree\n")) return 3;
    if (RecentLogOffset("abc",0)!=3 || RecentLogOffset(nullptr,100)!=0) return 4;
    std::string text;
    for (int i=0;i<101;++i) text += "line\r\n";
    if (RecentLogOffset(text.c_str(),100)!=6) return 5;
    const char* partial = "one\ntwo\nthree";
    if (strcmp(partial+RecentLogOffset(partial,2),"two\nthree")) return 6;
    char history[16] = "one\ntwo\nthree\n";
    if (!AppendRecentLog(history,sizeof(history),"four\n",100) || strcmp(history,"two\nthree\nfour\n")) return 7;
    if (!AppendRecentLog(history,sizeof(history),"five\n",2) || strcmp(history,"four\nfive\n")) return 8;
    if (AppendRecentLog(history,sizeof(history),"1234567890123456",2) || strcmp(history,"four\nfive\n")) return 9;
    char broken[4]={'x','x','x','x'};
    if (AppendRecentLog(broken,sizeof(broken),"a",1)) return 10;
    char row[32];
    if (!FormatCsvLogRow(row,"time","1;2") || strcmp(row,"time; 1;2\r\n")) return 11;
    if (!FormatCsvLogRow(row,nullptr,"header") || strcmp(row,"header\r\n")) return 12;
    if (!FormatCsvLogRow(row,"time",nullptr) || strcmp(row,"\r\n")) return 13;
    if (FormatCsvLogRow(row,"time","123456789012345678901234567890") || row[0]) return 14;
    puts("14 log history and CSV bounds checks passed");
    return 0;
}
