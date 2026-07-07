#pragma once
#include "Option.hpp"

namespace Greeks {

double delta(const Option& opt);
double gamma(const Option& opt);
double vega(const Option& opt);
double theta(const Option& opt);
double rho(const Option& opt);

}
