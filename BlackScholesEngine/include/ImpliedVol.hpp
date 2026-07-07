#pragma once
#include "Option.hpp"

namespace ImpliedVol {

struct Result {
    double vol;
    int iterations;
    bool converged;
    const char* method;
};

Result newtonRaphson(Option opt, double marketPrice, double tol = 1e-8, int maxIter = 100);
Result brent(Option opt, double marketPrice, double tol = 1e-8, int maxIter = 100);
Result solve(Option opt, double marketPrice, double tol = 1e-8, int maxIter = 100);

}
