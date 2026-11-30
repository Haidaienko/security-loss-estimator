# Security Loss Estimator (C++17 / CMake)

Програма для оцінювання можливих збитків інформаційної системи внаслідок реалізації атак зловмисників.

## Структура проєкту

```text
security_loss_project/
├── CMakeLists.txt
├── include/
│   └── security/
│       └── loss_calculator.hpp
├── src/
│   └── loss_calculator.cpp
└── app/
    └── main.cpp
```

## Формула розрахунку

$$Z = P \cdot (1 - L) \cdot U \cdot \lambda \cdot 365 \cdot T$$

- `P` — ймовірність реалізації атаки, `[0; 1]`
- `L` — рівень зниження ймовірності внаслідок засобів захисту, `[0; 1]`
- `U` — оцінне значення збитків від однієї атаки, `>= 0`
- `lambda` — інтенсивність потоку атак за добу, `>= 0`
- `T` — період оцінювання у роках, `> 0` (при `T = 1` — річні збитки)

## Збирання та запуск (C++17)

```powershell
cmake -S . -B build -G Ninja
cmake --build build
.\build\security_app.exe
```
