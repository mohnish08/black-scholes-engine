#include "Greeks.hpp"
#include "BlackScholes.hpp"
#include "Utils.hpp"
#include <cmath>

namespace Greeks {

double delta(const Option& opt) {
    const double D1 = BlackScholes::d1(opt);
    const double dfQ = std::exp(-opt.q * opt.T);
    if (opt.type == OptionType::Call) return dfQ * Utils::normCDF(D1);
    return dfQ * (Utils::normCDF(D1) - 1.0);
}

double gamma(const Option& opt) {
    const double D1 = BlackScholes::d1(opt);
    const double dfQ = std::exp(-opt.q * opt.T);
    return dfQ * Utils::normPDF(D1) / (opt.S * opt.sigma * std::sqrt(opt.T));
}

double vega(const Option& opt) {
    const double D1 = BlackScholes::d1(opt);
    const double dfQ = std::exp(-opt.q * opt.T);
    return opt.S * dfQ * Utils::normPDF(D1) * std::sqrt(opt.T);
}

double theta(const Option& opt) {
    const double D1 = BlackScholes::d1(opt);
    const double D2 = BlackScholes::d2(opt);
    const double dfQ = std::exp(-opt.q * opt.T);
    const double dfR = std::exp(-opt.r * opt.T);
    const double term1 = -dfQ * opt.S * Utils::normPDF(D1) * opt.sigma / (2.0 * std::sqrt(opt.T));

    if (opt.type == OptionType::Call) {
        return term1 - opt.r * opt.K * dfR * Utils::normCDF(D2)
               + opt.q * opt.S * dfQ * Utils::normCDF(D1);
    }
    return term1 + opt.r * opt.K * dfR * Utils::normCDF(-D2)
           - opt.q * opt.S * dfQ * Utils::normCDF(-D1);
}

double rho(const Option& opt) {
    const double D2 = BlackScholes::d2(opt);
    const double dfR = std::exp(-opt.r * opt.T);
    if (opt.type == OptionType::Call) return opt.K * opt.T * dfR * Utils::normCDF(D2);
    return -opt.K * opt.T * dfR * Utils::normCDF(-D2);
}

}
