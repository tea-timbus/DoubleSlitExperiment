#include "dse/services/physical_constants.hpp"

#include <gtest/gtest.h>

namespace c = dse::services::constants;

TEST(PhysicalConstants, ExactSiValues) {
    // Since 2019 these are exact by definition of the SI units.
    EXPECT_DOUBLE_EQ(c::planck, 6.62607015e-34);
    EXPECT_DOUBLE_EQ(c::speedOfLight, 299792458.0);
    EXPECT_DOUBLE_EQ(c::elementaryCharge, 1.602176634e-19);
}

TEST(PhysicalConstants, PhotonEnergyWavelengthProduct) {
    // Known value: h*c = 1239.84198 eV·nm, so a 500 nm photon has about 2.48 eV.
    const double hcInEvNm = c::planck * c::speedOfLight / c::elementaryCharge * 1e9;
    EXPECT_NEAR(hcInEvNm, 1239.84198, 1e-5);
}

TEST(PhysicalConstants, ElectronRestEnergy) {
    // Known value: m_e * c^2 = 510998.95 eV (0.511 MeV).
    const double restEnergyEv =
        c::electronMass * c::speedOfLight * c::speedOfLight / c::elementaryCharge;
    EXPECT_NEAR(restEnergyEv, 510998.95, 0.01);
}
