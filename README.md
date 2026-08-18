# Monte Carlo Heston Barrier Option Pricer

A C++17 console tool that prices knock-out barrier options (down-and-out or
up-and-out, call or put) by Monte Carlo under the Heston stochastic
volatility model, and estimates Delta and Vega by finite differences.

Barrier options are path-dependent, so there's no neat closed form once you
add stochastic volatility — which makes them a natural excuse to build a
proper Monte Carlo engine.

## How it works

- Heston dynamics are simulated with an Euler scheme: the variance process is
  floored at zero each step, and the two Brownian shocks are correlated via
  `z2 = ρ·z1 + √(1−ρ²)·z2`.
- Each pricing runs 10,000 paths of 252 steps (daily monitoring over a
  one-year horizon), with antithetic variates — every draw also prices the
  mirrored path, which roughly halves the variance for free.
- The work is split across all available hardware threads with `std::thread`
  and the partial sums are combined at the end.
- A path is knocked out the moment it touches the barrier; surviving paths
  pay the discounted vanilla payoff at expiry.
- Delta and Vega come from central finite differences (bump S₀ by ±1.0, v₀ by
  ±0.01), each requiring two further full pricings.
- The first five paths are exported to `path_1.csv` … `path_5.csv` so you can
  plot what the simulated price paths actually look like (samples committed).

## Building and running

Open the solution in Visual Studio and run, or:

```
cd Project1
g++ -std=c++17 -O2 -pthread main.cpp heston_model.cpp barrier_option.cpp Utils.cpp -o pricer
./pricer
```

The program prompts for the model and option parameters. A sensible starting
set if you just want to see it price something:

```
S0=100  v0=0.04  r=0.05  T=1  kappa=2  theta=0.04  xi=0.3  rho=-0.7
strike=100  barrier=90  maturity=1  rate=0.05  type=0 (down-and-out)  call=1
```

## Known limitations

Worth being upfront about these:

- **Discrete barrier monitoring.** The barrier is checked at 252 points, not
  continuously, so knock-outs between steps are missed and the price is
  biased high relative to a continuously monitored barrier (a
  Broadie–Glasserman continuity correction would be the fix).
- **Noisy Greeks.** The finite-difference bumps don't reuse common random
  numbers — each pricing draws fresh seeds — so Delta and especially Vega are
  noisy at 10k paths. Fixing the seeds across bumped runs is the obvious
  improvement.
- **Not reproducible run-to-run.** Every thread seeds from
  `std::random_device`, which is realistic but means two runs won't agree
  exactly. A seed flag is on the list.
