#include "PDESolver.hpp"
#include <vector>
#include <cmath>
#include <algorithm>

namespace PDESolver {

namespace {

// Thomas algorithm for tridiagonal system
void thomasSolve(std::vector<double>& a, std::vector<double>& b,
                  std::vector<double>& c, std::vector<double>& d) {
    const size_t n = b.size();
    for (size_t i = 1; i < n; ++i) {
        double m = a[i] / b[i - 1];
        b[i] -= m * c[i - 1];
        d[i] -= m * d[i - 1];
    }
    d[n - 1] /= b[n - 1];
    for (int i = static_cast<int>(n) - 2; i >= 0; --i) {
        d[i] = (d[i] - c[i] * d[i + 1]) / b[i];
    }
}

}

double crankNicolson(const Option& opt, int Smax_mult, int M, int N) {
    const double Smax = Smax_mult * opt.K;
    const double dS = Smax / M;
    const double dt = opt.T / N;
    const bool isCall = (opt.type == OptionType::Call);

    std::vector<double> V(M + 1);
    for (int i = 0; i <= M; ++i) {
        double S = i * dS;
        V[i] = isCall ? std::max(S - opt.K, 0.0) : std::max(opt.K - S, 0.0);
    }

    std::vector<double> a(M - 1), b(M - 1), c(M - 1), alpha(M - 1), beta(M - 1), gamma(M - 1);

    for (int i = 1; i < M; ++i) {
        double sig2 = opt.sigma * opt.sigma;
        double A = 0.25 * dt * (sig2 * i * i - opt.r * i);
        double Bc = -0.5 * dt * (sig2 * i * i + opt.r);
        double C = 0.25 * dt * (sig2 * i * i + opt.r * i);

        alpha[i - 1] = -A; beta[i - 1] = 1.0 - Bc; gamma[i - 1] = -C;
        a[i - 1] = A;      b[i - 1] = 1.0 + Bc;    c[i - 1] = C;
    }

    for (int step = 0; step < N; ++step) {
        double tau = opt.T - step * dt;
        double boundLow = isCall ? 0.0 : opt.K * std::exp(-opt.r * tau);
        double boundHigh = isCall ? (Smax - opt.K * std::exp(-opt.r * tau)) : 0.0;

        std::vector<double> rhs(M - 1);
        for (int i = 1; i < M; ++i) {
            rhs[i - 1] = a[i - 1] * V[i - 1] + b[i - 1] * V[i] + c[i - 1] * V[i + 1];
        }
        rhs[0]     -= alpha[0] * boundLow;
        rhs[M - 2] -= gamma[M - 2] * boundHigh;

        std::vector<double> aa = alpha, bb = beta, cc = gamma;
        thomasSolve(aa, bb, cc, rhs);

        for (int i = 1; i < M; ++i) V[i] = rhs[i - 1];
        V[0] = boundLow;
        V[M] = boundHigh;
    }

    double pos = opt.S / dS;
    int idx = static_cast<int>(pos);
    idx = std::clamp(idx, 0, M - 1);
    double frac = pos - idx;
    return V[idx] * (1.0 - frac) + V[idx + 1] * frac;
}

}
