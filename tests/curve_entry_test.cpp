#include "../fancontrol/curve_entry.h"
#include <cassert>
int main() {
    CurveEntry e = {9, 9, 9, 9};
    assert(parse_curve_entry("50 2 0 5 // comment", e));
    assert(e.temp == 50 && e.fan == 2 && e.hystUp == 0 && e.hystDown == 5);
    assert(parse_curve_entry("60 3", e));
    assert(e.temp == 60 && e.fan == 3 && e.hystUp == 0 && e.hystDown == 0);
    assert(!parse_curve_entry("50", e));
    assert(!parse_curve_entry("-1 7", e));
    assert(!parse_curve_entry("60 nope", e));
    assert(!parse_curve_entry("999999999999999999999 7", e));
    assert(!parse_curve_entry("60 7 0 -4", e));
    assert(!parse_curve_entry("2147483647 7 1 0", e));
    assert(!parse_curve_entry("60 7 junk", e));
}
