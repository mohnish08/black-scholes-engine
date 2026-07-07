#include <gtest/gtest.h>
#include "Option.hpp"
#include "BlackScholes.hpp"
#include "PDESolver.hpp"

TEST(PDE, CallMatchesAnalytical) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Call};
    double bs = BlackScholes::price(opt);
    double pde = PDESolver::crankNicolson(opt);
    EXPECT_NEAR(pde, bs, 0.05);
}

TEST(PDE, PutMatchesAnalytical) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Put};
    double bs = BlackScholes::price(opt);
    double pde = PDESolver::crankNicolson(opt);
    EXPECT_NEAR(pde, bs, 0.05);
}

TEST(PDE, ITMCallMatchesAnalytical) {
    Option opt{120.0, 100.0, 0.5, 0.03, 0.25, 0.0, OptionType::Call};
    double bs = BlackScholes::price(opt);
    double pde = PDESolver::crankNicolson(opt);
    EXPECT_NEAR(pde, bs, 0.1);
}

TEST(PDE, FinerGridImprovesAccuracy) {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Call};
    double bs = BlackScholes::price(opt);
    double coarse = PDESolver::crankNicolson(opt, 3, 50, 200);
    double fine = PDESolver::crankNicolson(opt, 3, 400, 4000);
    EXPECT_LE(std::abs(fine - bs), std::abs(coarse - bs) + 1e-6);
}
