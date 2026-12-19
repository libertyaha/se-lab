#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif
#include "lab.h"

const int LAB_VARIANT = 3;

template <class T> T read(const char* prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw std::runtime_error("No input data");
    return checkValidInput<T>(line);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        double a = read<double>("Range start: ");
        double b = read<double>("Range end: ");
        double h = read<double>("Step: ");
        int n = read<int>("n: ");
        checkValidParams(LAB_VARIANT, n);
        if (!(h > 0) || a > b || (b - a) / h > 10000)
            throw std::invalid_argument("Invalid range or step");
        int steps = static_cast<int>((b - a) / h + 1e-9);
        for (int k = 0; k <= steps; ++k) {
            double x = a + k * h;
            if (std::fabs(x) < 1e-12) x = 0;
            try {
                double y = calculate(LAB_VARIANT, x, n);
                std::cout << "x = " << x << "  y = " << y << '\n';
            }
            catch (const std::exception& e) {
                std::cout << "x = " << x << "  error: " << e.what() << '\n';
            }
        }
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << '\n';
        return 1;
    }
}
