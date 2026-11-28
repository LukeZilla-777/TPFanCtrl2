#include "../fancontrol/curve_capacity.h"
#include <cassert>
int main() {
    CurveCapacity curve(32);
    assert(!curve.overflowed());
    for (int i = 0; i < 31; ++i) { assert(curve.accept()); assert(curve.count() == i + 1); }
    assert(!curve.accept());
    assert(curve.overflowed());
    assert(curve.count() == 31);
    assert(!curve.accept());
    assert(curve.count() == 31);
    CurveCapacity empty(1);
    assert(!empty.accept());
    assert(empty.overflowed());
}
