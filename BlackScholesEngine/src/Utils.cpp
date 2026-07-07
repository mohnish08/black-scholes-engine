#include "Utils.hpp"
#include <cmath>

namespace Utils {

double normCDF(double x) {
    return 0.5 * std::erfc(-x / std::sqrt(2.0));
}

double normPDF(double x) {
    static const double invSqrt2Pi = 1.0 / std::sqrt(2.0 * M_PI);
    return invSqrt2Pi * std::exp(-0.5 * x * x);
}

Timer::Timer() : start_(std::chrono::high_resolution_clock::now()) {}

double Timer::elapsedMs() const {
    auto end = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(end - start_).count();
}

void Timer::reset() {
    start_ = std::chrono::high_resolution_clock::now();
}

}
