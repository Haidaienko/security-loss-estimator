#ifndef SECURITY_LOSS_CALCULATOR_HPP
#define SECURITY_LOSS_CALCULATOR_HPP

namespace security {

struct RiskParameters {
    double attackProbability;     // P: ймовірність реалізації атаки [0, 1]
    double protectionReduction;   // L: рівень зниження ймовірності внаслідок захисту [0, 1]
    double singleAttackLoss;      // U: оцінне значення збитків від однієї атаки (>= 0)
    double attackIntensity;       // lambda: інтенсивність потоку атак за добу (>= 0)
    double evaluationPeriod;      // T: період оцінювання у роках (> 0)
};

// Перевіряє коректність вхідних параметрів; у разі порушення обмежень кидає std::invalid_argument
void validateParameters(const RiskParameters& params);

// Обчислює очікувані збитки за формулою Z = P * (1 - L) * U * lambda * 365 * T
// (для періоду T = 1 рік отримуємо річні збитки Z = P * (1 - L) * U * lambda * 365)
double calculateExpectedLoss(const RiskParameters& params);

// Перевантаження для прямого передавання параметрів
double calculateExpectedLoss(double P, double L, double U, double lambda, double T = 1.0);

} // namespace security

#endif // SECURITY_LOSS_CALCULATOR_HPP
