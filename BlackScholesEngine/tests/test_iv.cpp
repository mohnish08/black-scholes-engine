#include <gtest/gtest.h>
#include "Option.hpp"
#include "BlackScholes.hpp"
#include "ImpliedVol.hpp"

TEST(ImpliedVol, NewtonRecoversKnownSigma) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.25, 0.0, OptionType::Call};
    double price = BlackScholes::price(opt);
    auto res = ImpliedVol::newtonRaphson(opt, price);
    EXPECT_TRUE(res.converged);
    EXPECT_NEAR(res.vol, 0.25, 1e-4);
}

TEST(ImpliedVol, BrentRecoversKnownSigma) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.25, 0.0, OptionType::Put};
    double price = BlackScholes::price(opt);
    auto res = ImpliedVol::brent(opt, price);
    EXPECT_TRUE(res.converged);
    EXPECT_NEAR(res.vol, 0.25, 1e-4);
}

TEST(ImpliedVol, SolveFallbackWorks) {
    Option opt{100.0, 100.0, 0.5, 0.03, 0.4, 0.0, OptionType::Call};
    double price = BlackScholes::price(opt);
    auto res = ImpliedVol::solve(opt, price);
    EXPECT_TRUE(res.converged);
    EXPECT_NEAR(res.vol, 0.4, 1e-3);
}

TEST(ImpliedVol, DeepOTMHighVol) {
    Option opt{100.0, 150.0, 1.0, 0.05, 0.6, 0.0, OptionType::Call};
    double price = BlackScholes::price(opt);
    auto res = ImpliedVol::solve(opt, price);
    EXPECT_TRUE(res.converged);
    EXPECT_NEAR(res.vol, 0.6, 1e-3);
}
