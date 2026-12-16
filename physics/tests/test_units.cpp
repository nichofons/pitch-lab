#include <doctest/doctest.h>

#include "pitchlab/physics/units.hpp"

using namespace pitchlab::physics;

TEST_CASE("mph and ft/s convert both ways") {
  CHECK(mph_to_fps(60.0) == doctest::Approx(88.0));
  CHECK(fps_to_mph(mph_to_fps(95.3)) == doctest::Approx(95.3));
}

TEST_CASE("plate geometry constants") {
  CHECK(kPlateDepthFt * kInchesPerFoot == doctest::Approx(17.0));
  CHECK(kRubberDistanceFt == doctest::Approx(60.5));
}
