#include "heston_model.h"
#include <cmath>
#include "Utils.h"

HestonModel::HestonModel(double S0, double v0, double r, double T, double kappa, double theta, double xi, double rho)
    : S0(S0), v0(v0), r(r), T(T), kappa(kappa), theta(theta), xi(xi), rho(rho) {
    if (S0 <= 0 || v0 < 0 || T <= 0 || kappa < 0 || theta < 0 || xi < 0 || r < 0) {
        throw std::invalid_argument("Invalid Heston model parameters");
    }
}

std::vector<std::pair<double, double>> HestonModel::simulatePath(int steps, std::mt19937& gen, bool antithetic) const {
    double dt = T / steps;
    double S = S0;
    double v = v0;

    std::vector<std::pair<double, double>> path;
    path.reserve(steps + 1);
    path.emplace_back(0.0, S);

    for (int i = 1; i <= steps; ++i) {
        double z1, z2;
        generateCorrelatedNormals(rho, gen, z1, z2);
        if (antithetic) {
            z1 = -z1;
            z2 = -z2;
        }

        v = std::max(0.0, v + kappa * (theta - v) * dt + xi * std::sqrt(std::max(v, 0.0)) * std::sqrt(dt) * z2);
        S = S * std::exp((r - 0.5 * v) * dt + std::sqrt(std::max(v, 0.0)) * std::sqrt(dt) * z1);

        path.emplace_back(i * dt, S);
    }

    return path;
}