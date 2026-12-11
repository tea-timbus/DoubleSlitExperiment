#pragma once

namespace dse::maths {

// Returns true if a and b are equal up to the given tolerance, using
// |a - b| <= tolerance * max(1, |a|, |b|) (absolute near zero, relative for
// large numbers). Returns false if either number is NaN.
// Throws std::invalid_argument if tolerance is negative, NaN or infinite.
[[nodiscard]] bool nearlyEqual(double a, double b, double tolerance = 1e-12);

} // namespace dse::maths
