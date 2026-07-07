#include <gtest/gtest.h>
#include "Option.hpp"
#include "BlackScholes.hpp"
#include "Greeks.hpp"
#include <cmath>

namespace {
Option makeCall() { return {100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Call}; }
Option makePut()  { return {100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Put}; }
}

TEST(Pricing, CallPriceKnownValue) {
    EXPECT_NEAR(BlackScholes::price(makeCall()), 10.4506, 1e-3);
}

TEST(Pricing, PutPriceKnownValue) {
    EXPECT_NEAR(BlackScholes::price(makePut()), 5.5735, 1e-3);
}

TEST(Pricing, PutCallParity) {
    Option c = makeCall();
    Option p = makePut();
    double lhs = BlackScholes::price(c) - BlackScholes::price(p);
    double rhs = c.S - c.K * std::exp(-c.r * c.T);
    EXPECT_NEAR(lhs, rhs, 1e-6);
}

TEST(Greeks, CallDeltaRange) {
    double d = Greeks::delta(makeCall());
    EXPECT_GT(d, 0.0);
    EXPECT_LT(d, 1.0);
}

TEST(Greeks, PutDeltaRange) {
    double d = Greeks::delta(makePut());
    EXPECT_GT(d, -1.0);
    EXPECT_LT(d, 0.0);
}

TEST(Greeks, GammaPositive) {
    EXPECT_GT(Greeks::gamma(makeCall()), 0.0);
}

TEST(Greeks, VegaPositive) {
    EXPECT_GT(Greeks::vega(makeCall()), 0.0);
}

TEST(Greeks, VegaSameForCallPut) {
    EXPECT_NEAR(Greeks::vega(makeCall()), Greeks::vega(makePut()), 1e-9);
}
