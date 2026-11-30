#include "security/loss_calculator.hpp"

#include <iomanip>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

bool readDouble(const std::string& prompt, double& value) {
    std::cout << prompt;
    if (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    return true;
}

void runSingleCalculation() {
    security::RiskParameters params{};

    if (!readDouble("Введіть ймовірність реалізації атаки P [0..1]: ", params.attackProbability) ||
        !readDouble("Введіть рівень зниження ймовірності завдяки захисту L [0..1]: ", params.protectionReduction) ||
        !readDouble("Введіть оцінні збитки від однієї атаки U (>= 0): ", params.singleAttackLoss) ||
        !readDouble("Введіть інтенсивність потоку атак за добу lambda (>= 0): ", params.attackIntensity) ||
        !readDouble("Введіть період оцінювання T у роках (> 0, напр. 1): ", params.evaluationPeriod)) {
        std::cerr << "Помилка введення: очікувалося числове значення.\n";
        return;
    }

    try {
        const double totalLoss = security::calculateExpectedLoss(params);
        const double annualLoss = security::calculateExpectedLoss(
            params.attackProbability,
            params.protectionReduction,
            params.singleAttackLoss,
            params.attackIntensity,
            1.0
        );

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "\n--- Результат розрахунку ---\n";
        std::cout << "Річні очікувані збитки (Z = P*(1-L)*U*lambda*365): " << annualLoss << " грн\n";
        std::cout << "Очікувані збитки за період T = " << params.evaluationPeriod
                  << " р.: " << totalLoss << " грн\n";
    } catch (const std::invalid_argument& ex) {
        std::cerr << "Помилка валідації: " << ex.what() << '\n';
    }
}

void runDemoTests() {
    struct TestCase {
        std::string name;
        security::RiskParameters params;
    };

    const TestCase cases[] = {
        {"Набір 1 (типова система, 1 рік)",        {0.4, 0.7, 50000.0, 0.05, 1.0}},
        {"Набір 2 (високий захист, 1 рік)",        {0.6, 0.9, 120000.0, 0.1, 1.0}},
        {"Набір 3 (слабкий захист, 2 роки)",       {0.5, 0.2, 30000.0, 0.02, 2.0}},
        {"Набір 4 (повний захист L = 1)",          {0.8, 1.0, 80000.0, 0.2, 1.0}},
        {"Набір 5 (некоректні дані: P = 1.5)",     {1.5, 0.5, 10000.0, 0.1, 1.0}},
        {"Набір 6 (некоректні дані: U = -1000)",   {0.3, 0.5, -1000.0, 0.1, 1.0}}
    };

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\n=== Перевірка роботи на кількох наборах вхідних даних ===\n";

    for (const auto& tc : cases) {
        std::cout << "\n" << tc.name << '\n';
        std::cout << "  Параметри: P=" << tc.params.attackProbability
                  << ", L=" << tc.params.protectionReduction
                  << ", U=" << tc.params.singleAttackLoss
                  << ", lambda=" << tc.params.attackIntensity
                  << ", T=" << tc.params.evaluationPeriod << '\n';
        try {
            const double result = security::calculateExpectedLoss(tc.params);
            std::cout << "  Очікувані збитки Z = " << result << " грн\n";
        } catch (const std::invalid_argument& ex) {
            std::cout << "  Відхилено перевіркою: " << ex.what() << '\n';
        }
    }
}

} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    std::cout << "Оцінювання можливих збитків інформаційної системи від атак\n";

    while (true) {
        std::cout << "\nМеню:\n"
                  << "1 - Розрахунок за введеними значеннями\n"
                  << "2 - Перевірка на готових наборах даних\n"
                  << "0 - Вихід\n"
                  << "Оберіть дію: ";

        int choice = -1;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Некоректний вибір. Введіть 0, 1 або 2.\n";
            continue;
        }

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            runSingleCalculation();
        } else if (choice == 2) {
            runDemoTests();
        } else {
            std::cout << "Невідомий пункт меню.\n";
        }
    }

    return 0;
}
