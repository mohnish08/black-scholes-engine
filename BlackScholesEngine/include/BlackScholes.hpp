#pragma once
#include "Option.hpp"

namespace BlackScholes {

double d1(const Option& opt);
double d2(const Option& opt);
double price(const Option& opt);

}
