#pragma once

namespace memento::ui_motion {

/*
 * Bound presentation-only transitions. This policy must never be used for
 * reminder deadlines, persistence timestamps or domain lifecycle timing.
 */
int duration_ms(int requested_ms, bool reduce_motion, bool eco_visuals) noexcept;

} // namespace memento::ui_motion
