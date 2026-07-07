#include "MonteCarlo.hpp"
#include <random>
#include <cmath>
#include <vector>
#include <algorithm>

namespace MonteCarlo {

Result priceEuropean(const Option& opt, long numPaths, bool antithetic, unsigned seed) {
    std::mt19937_64 rng(seed);
    std::normal_distribution<double> norm(0.0, 1.0);

    const double drift = (opt.r - opt.q - 0.5 * opt.sigma * opt.sigma) * opt.T;
    const double diffusion = opt.sigma * std::sqrt(opt.T);
    const double df = std::exp(-opt.r * opt.T);

    std::vector<double> payoffs;
    payoffs.reserve(antithetic ? numPaths : numPaths);

    long sims = antithetic ? numPaths / 2 : numPaths;

    auto payoff = [&](double ST) {
        return opt.type == OptionType::Call
            ? std::max(ST - opt.K, 0.0)
            : std::max(opt.K - ST, 0.0);
    };

    for (long i = 0; i < sims; ++i) {
        double z = norm(rng);
        double ST1 = opt.S * std::exp(drift + diffusion * z);
        payoffs.push_back(payoff(ST1));

        if (antithetic) {
            double ST2 = opt.S * std::exp(drift - diffusion * z);
            payoffs.push_back(payoff(ST2));
        }
    }

    const size_t n = payoffs.size();
    double mean = 0.0;
    for (double p : payoffs) mean += p;
    mean /= static_cast<double>(n);

    double var = 0.0;
    for (double p : payoffs) var += (p - mean) * (p - mean);
    var /= static_cast<double>(n - 1);

    double stderr_ = std::sqrt(var / static_cast<double>(n)) * df;
    double price = df * mean;

    return {price, stderr_, price - 1.96 * stderr_, price + 1.96 * stderr_};
}

}
