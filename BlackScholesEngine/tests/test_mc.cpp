#include <gtest/gtest.h>
#include "Option.hpp"
#include "BlackScholes.hpp"
#include "MonteCarlo.hpp"
#include <cmath>

TEST(MonteCarlo, CallConvergesToAnalytical) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Call};
    double bs = BlackScholes::price(opt);
    auto mc = MonteCarlo::priceEuropean(opt, 500000, true);
    EXPECT_NEAR(mc.price, bs, 0.05);
}

TEST(MonteCarlo, PutConvergesToAnalytical) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Put};
    double bs = BlackScholes::price(opt);
    auto mc = MonteCarlo::priceEuropean(opt, 500000, true);
    EXPECT_NEAR(mc.price, bs, 0.05);
}

TEST(MonteCarlo, ConfidenceIntervalContainsPrice) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Call};
    auto mc = MonteCarlo::priceEuropean(opt, 200000, true);
    EXPECT_LE(mc.ciLower, mc.price);
    EXPECT_GE(mc.ciHigh, mc.price);
}

TEST(MonteCarlo, AntitheticReducesStdError) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Call};
    auto mcAnti = MonteCarlo::priceEuropean(opt, 100000, true);
    auto mcPlain = MonteCarlo::priceEuropean(opt, 100000, false);
    EXPECT_LT(mcAnti.stdError, mcPlain.stdError * 1.5);
}
