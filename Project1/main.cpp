#include <iostream>
#include <vector>
#include <cmath>
#include <thread>
#include <mutex>
#include <numeric>
#include "heston_model.h"
#include "barrier_option.h"
#include "Utils.h"
#include "PathExport.h"

double monteCarloPrice(const HestonModel& model, const BarrierOption& option, int steps, int nPaths) {
    const int numThreads = std::thread::hardware_concurrency();
    int pathsPerThread = nPaths / numThreads;

    std::vector<std::thread> threads;
    std::vector<double> results(numThreads, 0.0);

    for (int t = 0; t < numThreads; ++t) {
        threads.emplace_back([&, t]() {
            std::mt19937 gen(std::random_device{}());
            double localSum = 0.0;

            for (int i = 0; i < pathsPerThread; ++i) {
                auto path = model.simulatePath(steps, gen);
                localSum += option.payoff(path);

                if (t == 0 && i < 5) { // Save 5 paths from thread 0
                    exportPathToCSV(path, "path_" + std::to_string(i + 1) + ".csv");
                }

                auto antiPath = model.simulatePath(steps, gen, true);
                localSum += option.payoff(antiPath);
            }

            results[t] = localSum;
            });
    }

    for (auto& thread : threads) {
        thread.join();
    }

    double total = std::accumulate(results.begin(), results.end(), 0.0);
    return total / (2.0 * nPaths);
}

double calculateDelta(const HestonModel& model, const BarrierOption& option, int steps, int nPaths, double deltaS = 1.0) {
    HestonModel up(model.getS0() + deltaS, model.getV0(), model.getR(), model.getT(), model.getKappa(), model.getTheta(), model.getXi(), model.getRho());
    HestonModel down(model.getS0() - deltaS, model.getV0(), model.getR(), model.getT(), model.getKappa(), model.getTheta(), model.getXi(), model.getRho());

    double priceUp = monteCarloPrice(up, option, steps, nPaths);
    double priceDown = monteCarloPrice(down, option, steps, nPaths);
    return (priceUp - priceDown) / (2.0 * deltaS);
}

double calculateVega(const HestonModel& model, const BarrierOption& option, int steps, int nPaths, double deltaV = 0.01) {
    HestonModel up(model.getS0(), model.getV0() + deltaV, model.getR(), model.getT(), model.getKappa(), model.getTheta(), model.getXi(), model.getRho());
    HestonModel down(model.getS0(), model.getV0() - deltaV, model.getR(), model.getT(), model.getKappa(), model.getTheta(), model.getXi(), model.getRho());

    double priceUp = monteCarloPrice(up, option, steps, nPaths);
    double priceDown = monteCarloPrice(down, option, steps, nPaths);
    return (priceUp - priceDown) / (2.0 * deltaV);
}

int main() {
    std::cout << "Monte Carlo Heston Barrier Option Pricer\n\n";

    double S0, v0, r, T, kappa, theta, xi, rho;
    double strike, barrier, maturity, optionRate;
    int barrierTypeInput, isCallInput;

    std::cout << "Enter initial stock price (S0): ";
    std::cin >> S0;
    std::cout << "Enter initial variance (v0): ";
    std::cin >> v0;
    std::cout << "Enter risk-free rate (r): ";
    std::cin >> r;
    std::cout << "Enter time to maturity (T): ";
    std::cin >> T;
    std::cout << "Enter kappa (mean reversion speed): ";
    std::cin >> kappa;
    std::cout << "Enter theta (long-run variance): ";
    std::cin >> theta;
    std::cout << "Enter xi (vol of vol): ";
    std::cin >> xi;
    std::cout << "Enter rho (correlation): ";
    std::cin >> rho;

    std::cout << "Enter strike price: ";
    std::cin >> strike;
    std::cout << "Enter barrier level: ";
    std::cin >> barrier;
    std::cout << "Enter option maturity: ";
    std::cin >> maturity;
    std::cout << "Enter option discount rate: ";
    std::cin >> optionRate;
    std::cout << "Enter barrier type (0 = Down-and-Out, 1 = Up-and-Out): ";
    std::cin >> barrierTypeInput;
    std::cout << "Enter 1 for Call option, 0 for Put: ";
    std::cin >> isCallInput;

    if (S0 <= 0 || v0 < 0 || T <= 0 || kappa < 0 || theta < 0 || xi < 0 || r < 0 || strike <= 0 || barrier <= 0 || maturity <= 0) {
        std::cerr << "Error: Invalid input parameters.\n";
        return 1;
    }

    BarrierType barrierType = (barrierTypeInput == 0) ? BarrierType::DownAndOut : BarrierType::UpAndOut;
    bool isCall = (isCallInput == 1);

    HestonModel model(S0, v0, r, T, kappa, theta, xi, rho);
    BarrierOption option(strike, barrier, maturity, optionRate, barrierType, isCall);

    int steps = 252;
    int nPaths = 10000;

    double price = monteCarloPrice(model, option, steps, nPaths);
    std::cout << "Monte Carlo Barrier Option Price: " << price << "\n";

    double delta = calculateDelta(model, option, steps, nPaths);
    std::cout << "Delta: " << delta << "\n";

    double vega = calculateVega(model, option, steps, nPaths);
    std::cout << "Vega: " << vega << "\n";

    std::cout << "\nExported 5 sample paths to CSV.\n";
    return 0;
}
