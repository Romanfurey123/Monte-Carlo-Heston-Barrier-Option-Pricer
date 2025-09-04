#ifndef BARRIER_OPTION_H
#define BARRIER_OPTION_H

#include <vector>
#include <utility>
#include <stdexcept>

enum class BarrierType {
    DownAndOut,
    UpAndOut
};

class BarrierOption {
public:
    BarrierOption(double strike, double barrier, double maturity, double r, BarrierType type, bool isCall)
        : strike(strike), barrier(barrier), maturity(maturity), r(r), type(type), isCall(isCall) {
        if (strike <= 0 || barrier <= 0 || maturity <= 0) {
            throw std::invalid_argument("Invalid option parameters");
        }
    }

    double payoff(const std::vector<std::pair<double, double>>& path) const;
    double getStrike() const { return strike; }
    double getBarrier() const { return barrier; }

private:
    double strike, barrier, maturity, r;
    BarrierType type;
    bool isCall;

    bool isKnockedOut(const std::vector<std::pair<double, double>>& path) const;
};

#endif // BARRIER_OPTION_H