#pragma once
#include <chrono>
#include <string>

namespace Utils {

double normCDF(double x);
double normPDF(double x);

class Timer {
public:
    Timer();
    double elapsedMs() const;
    void reset();
private:
    std::chrono::high_resolution_clock::time_point start_;
};

}
