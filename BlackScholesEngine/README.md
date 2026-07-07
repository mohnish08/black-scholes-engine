# Black-Scholes Option Pricing Engine

A modern C++20 quantitative finance engine implementing analytical, Monte Carlo,
and finite-difference PDE approaches to European option pricing, with implied
volatility calibration and Greeks.

## Features

- **Analytical Black-Scholes** pricing for European calls/puts
- **Greeks**: Delta, Gamma, Vega, Theta, Rho
- **Implied Volatility**: Newton-Raphson with automatic Brent's method fallback
- **Monte Carlo**: GBM simulation with antithetic variate variance reduction, 95% CI
- **PDE Solver**: Crank-Nicolson finite-difference scheme for the Black-Scholes PDE
- **Benchmarking** via `std::chrono` across all methods
- **20 unit tests** (GoogleTest) covering pricing, Greeks, IV, MC, and PDE accuracy

## Mathematical Models

**Black-Scholes formula**

```
C = S·e^(-qT)·N(d1) − K·e^(-rT)·N(d2)
P = K·e^(-rT)·N(-d2) − S·e^(-qT)·N(-d1)

d1 = [ln(S/K) + (r − q + σ²/2)T] / (σ√T)
d2 = d1 − σ√T
```

**PDE (Crank-Nicolson)**

```
∂V/∂t + ½σ²S²∂²V/∂S² + rS·∂V/∂S − rV = 0
```
Solved backward in time on a uniform grid via a tridiagonal (Thomas algorithm) solve,
averaging explicit and implicit spatial operators for second-order accuracy in time.

**Monte Carlo**

```
S_T = S₀·exp[(r − q − σ²/2)T + σ√T·Z],  Z ~ N(0,1)
```
Antithetic pairs (Z, −Z) reduce variance of the discounted payoff estimator.

## Build Instructions

Requires CMake ≥ 3.20, a C++20 compiler, and (optionally) GoogleTest for the test target.

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j
./main          # run demo
ctest           # run unit tests (if GTest found)
```

## Usage Example

```cpp
Option opt{100.0, 100.0, 1.0, 0.05, 0.2, 0.0, OptionType::Call};
double price = BlackScholes::price(opt);
double delta = Greeks::delta(opt);
auto iv      = ImpliedVol::solve(opt, price);
auto mc      = MonteCarlo::priceEuropean(opt, 1'000'000);
double pde   = PDESolver::crankNicolson(opt);
```

## Sample Output

```
Black-Scholes Price: 10.450584  (0.012687 ms)
Delta: 0.636831
Gamma: 0.018762
Vega:  37.524035
Theta: -6.414028
Rho:   53.232482

Implied Vol (Newton-Raphson): 0.200000  iters=0  converged=1  (0.000162 ms)

Monte Carlo Price: 10.449871  95% CI [10.420983, 10.478758]  (25.14 ms)
MC vs BS error: 0.000713

PDE (Crank-Nicolson) Price: 10.454432  (5.56 ms)
PDE vs BS error: 0.003849
```

## Benchmarks (S=K=100, T=1, r=0.05, σ=0.2)

| Method              | Time        | Abs. Error vs Analytical |
|---------------------|-------------|---------------------------|
| Black-Scholes       | ~0.01 ms    | —                          |
| Newton-Raphson IV   | ~0.001 ms   | < 1e-6 (vol)               |
| Monte Carlo (1M, AV)| ~25 ms      | ~7e-4                      |
| PDE Crank-Nicolson  | ~5.5 ms     | ~4e-3 (M=200, N=2000)      |

## Test Coverage

- Pricing: known-value checks, put-call parity
- Greeks: sign/range checks, call-put vega equivalence
- Implied Vol: recovery of known σ via Newton-Raphson and Brent, fallback path
- Monte Carlo: convergence to analytical price, CI validity, antithetic variance reduction
- PDE: convergence to analytical price, grid refinement improves accuracy

## Project Structure

```
project/
├── CMakeLists.txt
├── include/        # public headers
├── src/            # implementations + main.cpp demo
├── tests/          # GoogleTest unit tests
└── README.md
```
