#include "euclid_module.hpp"
#include <iostream>
#include <iomanip>

ull gcd(ull a, ull b) {
    while (b) {
        ull t = b;
        b = a % b;
        a = t;
    }
    return a;
}

ull modInverseEuclid(ull c, ull m) {
    std::cout << "\nРасширенный алгоритм Евклида\n";
    std::cout << "Задача: найти d, такое что " << c << " * d ≡ 1 mod " << m << "\n\n";

    std::cout << "Шаг 1: проверка НОД(" << c << ", " << m << ")\n";
    ull g = gcd(c, m);
    std::cout << "НОД = " << g;
    if (g != 1) {
        std::cout << " — обратный элемент не существует.\n\n";
        return 0;
    }
    std::cout << " — ok, обратный элемент существует.\n\n";

    std::cout << "Шаг 2: расширенный алгоритм Евклида\n";
    std::cout << "Ищем u, v: c*u + m*v = 1\n";
    std::cout << "Тогда d ≡ u mod m\n\n";

    ull a = c, b = m;
    long long u1 = 1, v1 = 0;
    long long u2 = 0, v2 = 1;

    std::cout << "Начало: u1=" << u1 << " v1=" << v1
              << " | u2=" << u2 << " v2=" << v2 << "\n\n";

    int step = 0;
    while (b != 0) {
        step++;
        ull q = a / b;
        ull r = a % b;

        long long u = u1 - (long long)q * u2;
        long long v = v1 - (long long)q * v2;

        std::cout << "Итерация " << step << ": "
                  << a << " = " << q << " * " << b << " + " << r << "\n";
        std::cout << "  u = " << u1 << " - " << q << "*" << u2 << " = " << u << "\n";
        std::cout << "  v = " << v1 << " - " << q << "*" << v2 << " = " << v << "\n\n";

        a = b; b = r;
        u1 = u2; v1 = v2;
        u2 = u;  v2 = v;
    }

    std::cout << "Алгоритм завершён: b = 0, a = НОД = " << a << "\n";
    std::cout << "Коэффициенты: u = " << u1 << ", v = " << v1 << "\n";
    std::cout << "Проверка: " << c << "*(" << u1 << ") + " << m << "*(" << v1
              << ") = " << (c * u1 + m * v1) << "\n\n";

    long long d = u1;
    if (d < 0) d += m;

    std::cout << "Шаг 3: приводим к положительному модулю\n";
    std::cout << "d = u mod m = " << u1 << " mod " << m << " = " << d << "\n\n";

    std::cout << "Результат: " << c << " * " << d << " ≡ 1 mod " << m << "\n";
    std::cout << "Проверка: " << c << " * " << d << " mod " << m
              << " = " << (c * d) % m << "\n\n";

    return (ull)d;
}