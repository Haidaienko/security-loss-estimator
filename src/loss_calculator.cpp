#include "security/loss_calculator.hpp"

#include <cmath>
#include <stdexcept>

namespace security {

namespace {
constexpr double kDaysPerYear = 365.0;
}

void validateParameters(const RiskParameters& params) {
    if (!std::isfinite(params.attackProbability) ||
        !std::isfinite(params.protectionReduction) ||
        !std::isfinite(params.singleAttackLoss) ||
        !std::isfinite(params.attackIntensity) ||
        !std::isfinite(params.evaluationPeriod)) {
        throw std::invalid_argument("Усі параметри повинні бути скінченними числами.");
    }

    if (params.attackProbability < 0.0 || params.attackProbability > 1.0) {
        throw std::invalid_argument("Ймовірність реалізації атаки (P) повинна бути в межах [0; 1].");
    }

    if (params.protectionReduction < 0.0 || params.protectionReduction > 1.0) {
        throw std::invalid_argument("Рівень зниження ймовірності захисту (L) повинен бути в межах [0; 1].");
    }

    if (params.singleAttackLoss < 0.0) {
        throw std::invalid_argument("Оцінні збитки від однієї атаки (U) не можуть бути від'ємними.");
    }

    if (params.attackIntensity < 0.0) {
        throw std::invalid_argument("Інтенсивність потоку атак (lambda) не може бути від'ємною.");
    }

    if (params.evaluationPeriod <= 0.0) {
        throw std::invalid_argument("Період оцінювання (T) повинен бути більшим за нуль.");
    }
}

double calculateExpectedLoss(const RiskParameters& params) {
    validateParameters(params);

    const double annualLoss =
        params.attackProbability *
        (1.0 - params.protectionReduction) *
        params.singleAttackLoss *
        params.attackIntensity *
        kDaysPerYear;

    return annualLoss * params.evaluationPeriod;
}

double calculateExpectedLoss(double P, double L, double U, double lambda, double T) {
    RiskParameters params{P, L, U, lambda, T};
    return calculateExpectedLoss(params);
}

} // namespace security
