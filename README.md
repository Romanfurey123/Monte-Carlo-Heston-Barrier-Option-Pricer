# Monte Carlo Option Pricing Simulator (C++)

## 📖 Overview
This project implements a Monte Carlo engine for pricing **barrier options** under the **Heston stochastic volatility model**.  
It simulates multiple price paths, estimates option payoffs, and calculates risk sensitivities such as **Delta** and **Vega**.  
Results are exported to CSV for further analysis in Excel/Python.

## ⚙️ Features
- Barrier option pricing using Monte Carlo simulation  
- Heston stochastic volatility dynamics  
- Random number generation (Mersenne Twister)  
- Calculation of sensitivities (Delta, Vega)  
- CSV export for results and analysis  

## 🧑‍💻 Technologies
- **C++17** (OOP, STL, multithreading for path simulations)  
- CSV export for interoperability  
- Git for version control  
