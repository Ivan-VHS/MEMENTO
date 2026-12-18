#include "ui_motion.hpp"

#include <cstdio>

namespace {

bool expect_duration(int requested, bool reduce_motion, bool eco_visuals, int expected)
{
    const int actual = memento::ui_motion::duration_ms(
        requested, reduce_motion, eco_visuals);
    if (actual == expected) return true;

    std::fprintf(stderr,
        "duration_ms(%d, %d, %d): expected %d, got %d\n",
        requested, reduce_motion ? 1 : 0, eco_visuals ? 1 : 0,
        expected, actual);
    return false;
}

} // namespace

int main()
{
    bool passed = true;
    passed &= expect_duration(-10, false, false, 0);
    passed &= expect_duration(0, false, false, 0);
    passed &= expect_duration(180, false, false, 180);
    passed &= expect_duration(900, false, false, 380);
    passed &= expect_duration(40, true, false, 40);
    passed &= expect_duration(220, true, false, 80);
    passed &= expect_duration(320, false, true, 80);
    passed &= expect_duration(320, true, true, 80);

    if (!passed) return 1;
    std::puts("MEMENTO UI motion policy: PASS");
    return 0;
}
