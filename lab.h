#pragma once
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>

inline double divide(double a, double b) {
    if (b == 0.0) throw std::domain_error("Ділення на нуль");
    return a / b;
}
template <class F> double sum(int from, int to, F f) {
    double s = 0;
    for (int i = from; i <= to; ++i) s += f(i);
    return s;
}
template <class F> double product(int from, int to, F f) {
    double p = 1;
    for (int i = from; i <= to; ++i) p *= f(i);
    return p;
}

inline void checkValidParams(int variant, int n) {
    if (variant < 1 || variant > 12) throw std::invalid_argument("Варіант має бути від 1 до 12");
    if (n < 1 || n > 100) throw std::invalid_argument("n має бути від 1 до 100");
}

// Перетворює рядок на число; зайві символи вважаються помилкою
template <class T> T checkValidInput(const std::string& text) {
    std::istringstream in(text);
    T value;
    if (!(in >> value) || !(in >> std::ws).eof())
        throw std::invalid_argument("Некоректне введення: " + text);
    return value;
}

inline double calculate(int v, double x, int n) {
    checkValidParams(v, n);
    double y = 0;
    switch (v) {
    case 1: y = x < 0 ? sum(1, n, [&](int i) { return (i + x) * (i + x); })
        : sum(0, n - 1, [&](int i) { return product(1, n, [&](int j) { return divide(x + i, i - j); }); });
        break;
    case 2: y = x < 0 ? sum(1, n - 1, [&](int i) { return sum(1, n, [&](int j) { return x - i + j; }); })
        : sum(0, n - 1, [&](int i) { return divide(x, i); });
        break;
    case 3: y = x < 0 ? product(2, n - 2, [](int j) { return j + 1.0; })
        : sum(0, n - 1, [&](int i) { return product(0, n - 1, [&](int j) { return x + i + 1.0 * j * j; }); });
        break;
    case 4: y = x <= 0 ? product(0, n - 1, [](int i) { return 1.0 * i * i + i; })
        : sum(0, n - 1, [&](int i) { return sum(0, n - 1, [&](int j) { return divide(x, i + j); }); });
        break;
    case 5: y = x <= 0 ? sum(2, n - 1, [&](int i) { return x / i; })
        : sum(0, n - 1, [&](int i) { return sum(0, i, [&](int j) { return divide(i, j + x); }); });
        break;
    case 6: y = x < 0 ? sum(1, n, [&](int i) { return sum(1, n, [&](int j) { return divide(1, x - i - j); }); })
        : product(0, n - 3, [&](int i) { return x - i; });
        break;
    case 7: y = x <= 0 ? sum(0, n - 1, [&](int i) { return sum(0, n - 1, [&](int j) { return divide(1, x - i + j); }); })
        : product(1, n, [&](int i) { return divide(1, x) - divide(1, i); });
        break;
    case 8: y = x < 0 ? sum(0, n, [&](int i) { return product(i, n - 1, [&](int j) { return 1.0 * i * i + j; }); })
        : sum(1, n - 2, [&](int i) { return i - x; });
        break;
    case 9: y = x < 0 ? sum(1, n - 1, [&](int) { return sum(1, n, [](int j) { return divide(j, 1.0 * j * j + j); }); })
        : x - sum(1, n - 1, [](int i) { return 1.0 * i; });
        break;
    case 10: y = x <= 0 ? sum(0, n, [&](int i) { return (x - i) * (x - i); })
        : product(1, n, [&](int i) { return product(0, n - 1, [&](int j) { return x - i - j; }); });
        break;
    case 11: y = x <= 0 ? product(0, n - 1, [](int i) { return 1.0 * i * i * i + i; })
        : sum(0, n - 1, [&](int i) { return sum(0, n - 1, [&](int j) { return divide(x, i + j); }); });
        break;
    case 12: y = x < 0 ? product(2, n - 2, [](int j) { return 1.0 * j * j; })
        : sum(0, n - 1, [&](int i) { return product(0, n - 1, [&](int j) { return x + 1.0 * i * i + j; }); });
        break;
    }
    if (!std::isfinite(y)) throw std::overflow_error("Результат завеликий");
    return y;
}
