#ifndef HESTON_MODEL_H
#define HESTON_MODEL_H

#include <vector>
#include <utility>
#include <random>

class HestonModel {
public:
    HestonModel(double S0, double v0, double r, double T, double kappa, double theta, double xi, double rho);
    std::vector<std::pair<double, double>> simulatePath(int steps, std::mt19937& gen, bool antithetic = false) const;
    double getS0() const { return S0; }
    double getV0() const { return v0; }
    double getR() const { return r; }
    double getT() const { return T; }
    double getKappa() const { return kappa; }
    double getTheta() const { return theta; }
    double getXi() const { return xi; }
    double getRho() const { return rho; }

private:
    double S0, v0, r, T;
    double kappa, theta, xi, rho;
};

#endif // HESTON_MODEL_H