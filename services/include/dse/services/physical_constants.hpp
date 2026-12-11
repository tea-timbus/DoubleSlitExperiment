#pragma once

// Physical constants in SI units (CODATA 2022).
namespace dse::services::constants {

inline constexpr double planck = 6.62607015e-34;          // h, J·s (exact)
inline constexpr double speedOfLight = 299'792'458.0;     // c, m/s (exact)
inline constexpr double elementaryCharge = 1.602176634e-19; // e, C (exact); 1 eV = e J
inline constexpr double electronMass = 9.1093837139e-31;  // m_e, kg

} // namespace dse::services::constants
