#include "../fancontrol/startup_delay.h"
#include <cassert>
#include <cstdint>
int main() {
    assert(startup_delay_allowed(120000, 120));
    assert(!startup_delay_allowed(121000, 120));
    assert(!startup_delay_allowed(0, -1));
    assert(!startup_delay_allowed(0, 0));
    assert(!startup_delay_allowed(0x100000000ULL + 100, 120));
    assert(startup_delay_remaining(1000, 1000, 3) == 3000);
    assert(startup_delay_remaining(1000, 3999, 3) == 1);
    assert(startup_delay_remaining(1000, 4000, 3) == 0);
    assert(startup_delay_remaining(1000, 4000, -1) == 0);
    assert(startup_delay_remaining(0xfffffff0ULL, 0x100000010ULL, 1) == 968);
    assert(startup_delay_remaining(0, 0, 2147483647) == 2147483647000ULL);
}
