#pragma once

enum class OptionType { Call, Put };

struct Option {
    double S;
    double K;
    double T;
    double r;
    double sigma;
    double q = 0.0;
    OptionType type;
};
