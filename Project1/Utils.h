#ifndef UTILS_H
#define UTILS_H

#include <random>

void generateCorrelatedNormals(double rho, std::mt19937& gen, double& z1, double& z2);

#endif // UTILS_H