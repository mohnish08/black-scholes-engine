#pragma once
#include "Option.hpp"

namespace MonteCarlo {

struct Result {
    double price;
    double stdError;
    double ciLower;
    double ciHigh;
};

Result priceEuropean(const Option& opt, long numPaths, bool antithetic = true, unsigned seed = 42);

}
