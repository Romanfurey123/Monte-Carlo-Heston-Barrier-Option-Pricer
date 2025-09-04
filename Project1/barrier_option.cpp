#include "barrier_option.h"
#include <cmath>

bool BarrierOption::isKnockedOut(const std::vector<std::pair<double, double>>& path) const {
    for (const auto& [t, S] : path) {
        if (type == BarrierType::DownAndOut && S <= barrier)
            return true;
        if (type == BarrierType::UpAndOut && S >= barrier)
            return true;
    }
    return false;
}

double BarrierOption::payoff(const std::vector<std::pair<double, double>>& path) const {
    if (isKnockedOut(path)) return 0.0;

    double ST = path.back().second;
    double intrinsic = isCall ? std::max(ST - strike, 0.0) : std::max(strike - ST, 0.0);

    return intrinsic * std::exp(-r * maturity); // Discounted payoff
}