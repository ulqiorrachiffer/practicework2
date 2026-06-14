#include "continued_fraction_module.hpp"
#include <iostream>
#include <iomanip>
#include <vector>

static ull gcd(ull a, ull b) {
    while (b) { ull t = b; b = a % b; a = t; }
    return a;
}

void solveDiophantine(ull A, ull B, long long D) {
    std::cout << "\n[Задание 6] Цепные дроби и диофантово уравнение\n\n";
    std::cout << "Уравнение: " << A << "a + " << B << "b = " << D << "\n\n";

    // Шаг 1: НОД
    ull g = gcd(A, B);
    std::cout << "Шаг 1: НОД(" << A << ", " << B << ") = " << g << "\n\n";

    // Шаг 2: цепная дробь (всегда показываем)
    std::cout << "Шаг 2: разложение " << A << "/" << B << " в цепную дробь\n\n";

    ull num = A, den = B;
    std::vector<ull> quotients;

    std::cout << "Алгоритм Евклида (деление с остатком):\n";
    int step = 0;
    while (den) {
        ull q = num / den;
        ull r = num % den;
        quotients.push_back(q);
        std::cout << "  " << num << " = " << q << " * " << den << " + " << r << "\n";
        num = den;
        den = r;
        step++;
    }

    std::cout << "\nЦепная дробь: [";
    for (size_t i = 0; i < quotients.size(); i++) {
        if (i) std::cout << "; ";
        std::cout << quotients[i];
    }
    std::cout << "]\n\n";

    // Шаг 3: подходящие дроби
    std::cout << "Шаг 3: вычисление подходящих дробей\n\n";

    std::vector<long long> P = {0, 1};
    std::vector<long long> Q = {1, 0};

    std::cout << std::setw(3) << "i"
              << std::setw(8) << "q_i"
              << std::setw(12) << "P_i"
              << std::setw(12) << "Q_i"
              << std::setw(16) << "P_i/Q_i" << "\n";
    std::cout << std::string(51, '-') << "\n";

    for (size_t i = 0; i < quotients.size(); i++) {
        long long p = quotients[i] * P.back() + P[P.size() - 2];
        long long q = quotients[i] * Q.back() + Q[Q.size() - 2];
        P.push_back(p);
        Q.push_back(q);

        std::cout << std::setw(3) << i
                  << std::setw(8) << quotients[i]
                  << std::setw(12) << p
                  << std::setw(12) << q
                  << std::setw(16) << std::fixed << std::setprecision(6)
                  << (double)p / q << "\n";
    }

    // Шаг 4: проверка решаемости
    std::cout << "\nШаг 4: проверка решаемости\n";
    std::cout << D << " делится на " << g << "? ";
    if (D % g != 0) {
        std::cout << "НЕТ — решений в целых числах нет.\n";
        std::cout << "Условие разрешимости: D должно делиться на НОД(" 
                  << A << ", " << B << ") = " << g << "\n";
        std::cout << D << " mod " << g << " = " << (D % g) << " ≠ 0\n\n";
        return;
    }
    std::cout << "ДА — решения есть.\n\n";

    // Сокращаем
    ull a0 = A / g, b0 = B / g;
    long long d0 = D / g;
    std::cout << "Сокращаем на " << g << ": " << a0 << "a + " << b0 << "b = " << d0 << "\n\n";

    // Частное решение
    std::cout << "Шаг 5: частное решение через подходящие дроби\n";
    size_t n = quotients.size();
    long long p_prev = P[n - 1];
    long long q_prev = Q[n - 1];

    long long x0 = q_prev;
    long long y0 = -p_prev;

    if (n % 2 == 0) {
        x0 = -x0;
        y0 = -y0;
    }

    std::cout << "Предпоследняя подходящая: P/Q = " << p_prev << "/" << q_prev << "\n";
    std::cout << a0 << "*" << q_prev << " + " << b0 << "*(" << -p_prev
              << ") = " << (a0 * q_prev + b0 * (-p_prev)) << "\n";

    x0 *= d0;
    y0 *= d0;

    std::cout << "Домножаем на d0 = " << d0 << ":\n";
    std::cout << "Частное решение: a = " << x0 << ", b = " << y0 << "\n";
    std::cout << "Проверка: " << A << "*(" << x0 << ") + " << B << "*(" << y0
              << ") = " << (A * x0 + B * y0) << "\n\n";

    // Общее решение
    std::cout << "Шаг 6: общее решение\n";
    std::cout << "a = " << x0 << " + " << B/g << " * t\n";
    std::cout << "b = " << y0 << " - " << A/g << " * t\n";
    std::cout << "t ∈ Z\n\n";

    std::cout << "Примеры:\n";
    std::cout << std::setw(5) << "t" << std::setw(10) << "a"
              << std::setw(10) << "b" << std::setw(18) << "проверка\n";
    for (int t = -2; t <= 2; t++) {
        long long a = x0 + (B/g) * t;
        long long b = y0 - (A/g) * t;
        std::cout << std::setw(5) << t
                  << std::setw(10) << a
                  << std::setw(10) << b
                  << std::setw(15) << A * a + B * b << "\n";
    }
    std::cout << "\n";
}