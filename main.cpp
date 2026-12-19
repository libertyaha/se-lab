#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include "lab.h"

const int VARIANT = 3; // <-- ВПИШІТЬ СВІЙ НОМЕР ВАРІАНТА (1..12)

template <class T> T read(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw std::runtime_error("Немає вхідних даних");
    return checkValidInput<T>(line);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        double a = read<double>("Початок діапазону: ");
        double b = read<double>("Кінець діапазону: ");
        double h = read<double>("Крок: ");
        int n = read<int>("n: ");
        checkValidParams(VARIANT, n);
        if (!(h > 0) || a > b || (b - a) / h > 10000)
            throw std::invalid_argument("Некоректний діапазон або крок");
        int steps = static_cast<int>((b - a) / h + 1e-9);
        for (int k = 0; k <= steps; ++k) {
            double x = a + k * h;
            if (std::fabs(x) < 1e-12) x = 0;
            try {
                double y = calculate(VARIANT, x, n);
                std::cout << "x = " << x << "  y = " << y << '\n';
            } catch (const std::exception& e) {
                std::cout << "x = " << x << "  помилка: " << e.what() << '\n';
            }
        }
    } catch (const std::exception& e) {
        std::cout << "Помилка: " << e.what() << '\n';
        return 1;
    }
}
