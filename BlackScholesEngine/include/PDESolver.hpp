#pragma once
#include "Option.hpp"

namespace PDESolver {

double crankNicolson(const Option& opt, int Smax_mult = 3, int M = 200, int N = 2000);

}
