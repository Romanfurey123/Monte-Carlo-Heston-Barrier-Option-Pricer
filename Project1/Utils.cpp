#include "Utils.h"
#include <random>

void generateCorrelatedNormals(double rho, std::mt19937& gen, double& z1, double& z2) {
    std::normal_distribution<> dist(0.0, 1.0);
    z1 = dist(gen);
    z2 = rho * z1 + std::sqrt(1.0 - rho * rho) * dist(gen);
}