#include "dse/maths/compare.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace dse::maths {

bool nearlyEqual(double a, double b, double tolerance) {
    if (!std::isfinite(tolerance) || tolerance < 0.0) {
        throw std::invalid_argument("nearlyEqual: tolerance must be finite and >= 0");
    }
    if (a == b) {
        return true; // also covers equal infinities
    }
    const double scale = std::max({1.0, std::abs(a), std::abs(b)});
    return std::abs(a - b) <= tolerance * scale; // false for NaN and inf
}

} // namespace dse::maths
