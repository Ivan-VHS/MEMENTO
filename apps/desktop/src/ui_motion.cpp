#include "ui_motion.hpp"

#include <algorithm>

namespace memento::ui_motion {

int duration_ms(int requested_ms, bool reduce_motion, bool eco_visuals) noexcept
{
    const int requested = std::max(0, requested_ms);
    const int limit = (reduce_motion || eco_visuals) ? 80 : 380;
    return std::min(requested, limit);
}

} // namespace memento::ui_motion
