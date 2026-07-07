#include "Option.hpp"
#include "BlackScholes.hpp"
#include "Greeks.hpp"
#include "ImpliedVol.hpp"
#include "MonteCarlo.hpp"
#include "PDESolver.hpp"
#include "Utils.hpp"
#include <iostream>
#include <iomanip>

int main() {
    Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Call};

    std::cout << std::fixed << std::setprecision(6);

    Utils::Timer t1;
    double bsPrice = BlackScholes::price(opt);
    double bsTime = t1.elapsedMs();
    std::cout << "Black-Scholes Price: " << bsPrice << "  (" << bsTime << " ms)\n";

    std::cout << "Delta: " << Greeks::delta(opt) << "\n";
    std::cout << "Gamma: " << Greeks::gamma(opt) << "\n";
    std::cout << "Vega:  " << Greeks::vega(opt) << "\n";
    std::cout << "Theta: " << Greeks::theta(opt) << "\n";
    std::cout << "Rho:   " << Greeks::rho(opt) << "\n\n";

    Utils::Timer t2;
    auto iv = ImpliedVol::solve(opt, bsPrice);
    double ivTime = t2.elapsedMs();
    std::cout << "Implied Vol (" << iv.method << "): " << iv.vol
              << "  iters=" << iv.iterations
              << "  converged=" << iv.converged
              << "  (" << ivTime << " ms)\n\n";

    Utils::Timer t3;
    auto mc = MonteCarlo::priceEuropean(opt, 1'000'000, true);
    double mcTime = t3.elapsedMs();
    std::cout << "Monte Carlo Price: " << mc.price
              << "  95% CI [" << mc.ciLower << ", " << mc.ciHigh << "]"
              << "  (" << mcTime << " ms)\n";
    std::cout << "MC vs BS error: " << std::abs(mc.price - bsPrice) << "\n\n";

    Utils::Timer t4;
    double pdePrice = PDESolver::crankNicolson(opt);
    double pdeTime = t4.elapsedMs();
    std::cout << "PDE (Crank-Nicolson) Price: " << pdePrice
              << "  (" << pdeTime << " ms)\n";
    std::cout << "PDE vs BS error: " << std::abs(pdePrice - bsPrice) << "\n";

    return 0;
}
