#include "pitchlab/physics/units.hpp"

namespace pitchlab::physics {

double mph_to_fps(double mph) { return mph * kFeetPerSecondPerMph; }

double fps_to_mph(double fps) { return fps / kFeetPerSecondPerMph; }

} // namespace pitchlab::physics
