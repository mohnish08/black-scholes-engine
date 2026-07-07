#include "ImpliedVol.hpp"
#include "BlackScholes.hpp"
#include "Greeks.hpp"
#include <cmath>
#include <algorithm>

namespace ImpliedVol {

Result newtonRaphson(Option opt, double marketPrice, double tol, int maxIter) {
    double sigma = 0.2;
    for (int i = 0; i < maxIter; ++i) {
        opt.sigma = sigma;
        double diff = BlackScholes::price(opt) - marketPrice;
        if (std::abs(diff) < tol) return {sigma, i, true, "Newton-Raphson"};
        double v = Greeks::vega(opt);
        if (v < 1e-10) break;
        sigma -= diff / v;
        if (sigma <= 0.0 || sigma > 5.0) break;
    }
    return {sigma, maxIter, false, "Newton-Raphson"};
}

Result brent(Option opt, double marketPrice, double tol, int maxIter) {
    double a = 1e-6, b = 5.0;
    auto f = [&](double sigma) {
        opt.sigma = sigma;
        return BlackScholes::price(opt) - marketPrice;
    };

    double fa = f(a), fb = f(b);
    if (fa * fb > 0.0) return {0.0, 0, false, "Brent"};

    double c = a, fc = fa, d = b - a, e = d;
    for (int i = 0; i < maxIter; ++i) {
        if (std::abs(fc) < std::abs(fb)) {
            a = b; b = c; c = a;
            fa = fb; fb = fc; fc = fa;
        }
        double tol1 = 2.0 * 1e-16 * std::abs(b) + 0.5 * tol;
        double xm = 0.5 * (c - b);
        if (std::abs(xm) <= tol1 || fb == 0.0) return {b, i, true, "Brent"};

        if (std::abs(e) >= tol1 && std::abs(fa) > std::abs(fb)) {
            double s = fb / fa, p, q, r;
            if (a == c) {
                p = 2.0 * xm * s;
                q = 1.0 - s;
            } else {
                q = fa / fc;
                r = fb / fc;
                p = s * (2.0 * xm * q * (q - r) - (b - a) * (r - 1.0));
                q = (q - 1.0) * (r - 1.0) * (s - 1.0);
            }
            if (p > 0.0) q = -q;
            p = std::abs(p);
            if (2.0 * p < std::min(3.0 * xm * q - std::abs(tol1 * q), std::abs(e * q))) {
                e = d; d = p / q;
            } else {
                d = xm; e = d;
            }
        } else {
            d = xm; e = d;
        }
        a = b; fa = fb;
        b += (std::abs(d) > tol1) ? d : (xm > 0.0 ? tol1 : -tol1);
        fb = f(b);
        if ((fb > 0.0) == (fc > 0.0)) { c = a; fc = fa; d = b - a; e = d; }
    }
    return {b, maxIter, false, "Brent"};
}

Result solve(Option opt, double marketPrice, double tol, int maxIter) {
    Result r = newtonRaphson(opt, marketPrice, tol, maxIter);
    if (r.converged) return r;
    return brent(opt, marketPrice, tol, maxIter);
}

}
