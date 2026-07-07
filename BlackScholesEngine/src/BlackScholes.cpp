#include "BlackScholes.hpp"
#include "Utils.hpp"
#include <cmath>
#include <stdexcept>

namespace BlackScholes {

double d1(const Option& opt) {
    if (opt.sigma <= 0.0 || opt.T <= 0.0) throw std::invalid_argument("sigma and T must be positive");
    return (std::log(opt.S / opt.K) + (opt.r - opt.q + 0.5 * opt.sigma * opt.sigma) * opt.T)
           / (opt.sigma * std::sqrt(opt.T));
}

double d2(const Option& opt) {
    return d1(opt) - opt.sigma * std::sqrt(opt.T);
}

double price(const Option& opt) {
    const double D1 = d1(opt);
    const double D2 = d2(opt);
    const double dfQ = std::exp(-opt.q * opt.T);
    const double dfR = std::exp(-opt.r * opt.T);

    if (opt.type == OptionType::Call) {
        return opt.S * dfQ * Utils::normCDF(D1) - opt.K * dfR * Utils::normCDF(D2);
    }
    return opt.K * dfR * Utils::normCDF(-D2) - opt.S * dfQ * Utils::normCDF(-D1);
}

}
