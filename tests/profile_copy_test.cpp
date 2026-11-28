#include "../fancontrol/profile_copy.h"
#include <cassert>
struct Active { int temp, fan, hystUp, hystDown; };
struct One { int temp1, fan1, hystUp1, hystDown1; };
struct Two { int temp2, fan2, hystUp2, hystDown2; };
int main() {
    Active a = {1, 2, 3, 4}; One one = {50, 2, 6, 9}; Two two = {80, 7, 1, 8};
    copy_profile1_entry(a, one);
    assert(a.temp == 50 && a.fan == 2 && a.hystUp == 6 && a.hystDown == 9);
    copy_profile2_entry(a, two);
    assert(a.temp == 80 && a.fan == 7 && a.hystUp == 1 && a.hystDown == 8);
}
