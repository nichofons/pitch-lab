#pragma once

// Units used throughout the physics code.
//
// Statcast and most baseball physics literature use feet, seconds and miles per hour, with the
// coordinate origin at the back tip of home plate: x toward the catcher's right (first-base side),
// y from home plate toward the pitcher, z up. Pitch Lab keeps those units internally so numbers can be
// compared with published values directly, and converts only at the edges.

namespace pitchlab::physics {

inline constexpr double kFeetPerInch = 1.0 / 12.0;
inline constexpr double kInchesPerFoot = 12.0;
inline constexpr double kFeetPerSecondPerMph = 5280.0 / 3600.0;

// Distance from the back tip of home plate to the front of the pitching rubber.
inline constexpr double kRubberDistanceFt = 60.5;
// Depth of home plate from its back tip to its front edge (17 inches).
inline constexpr double kPlateDepthFt = 17.0 / 12.0;

[[nodiscard]] double mph_to_fps(double mph);
[[nodiscard]] double fps_to_mph(double fps);

} // namespace pitchlab::physics
