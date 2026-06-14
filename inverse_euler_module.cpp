#include "inverse_euler_module.hpp"
#include <iostream>

static ull gcd(ull a, ull b) {
    while (b) { ull t = b; b = a % b; a = t; }
    return a;
}

static ull phi(ull n) {
    ull res = n;
    for (ull p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            res -= res / p;
        }
    }
    if (n > 1) res -= res / n;
    return res;
}

ull inverseEuler(ull c, ull m) {
    std::cout << "\n[Задание 3] c^(-1) mod m (теорема Эйлера)\n\n";

    if (m == 0) {
        std::cout << "Ошибка: модуль равен 0.\n";
        return 0;
    }
    if (c == 0) {
        std::cout << "Ошибка: c = 0, обратного нет.\n";
        return 0;
    }

    c %= m;
    if (c == 0) {
        std::cout << "Ошибка: c кратно m, обратного нет.\n";
        return 0;
    }

    ull g = gcd(c, m);
    std::cout << "Проверка: НОД(" << c << ", " << m << ") = " << g;
    if (g != 1) {
        std::cout << " ≠ 1 — обратного элемента нет.\n";
        return 0;
    }
    std::cout << " — ok\n";

    ull phi_m = phi(m);
    std::cout << "φ(" << m << ") = " << phi_m << "\n";
    std::cout << "d = c^(φ(m)-1) mod m = " << c << "^" << (phi_m - 1)
              << " mod " << m << "\n\n";

    ull exp = phi_m - 1;
    ull base = c, res = 1;

    std::cout << "Бинарное возведение:\n";
    while (exp) {
        if (exp & 1) {
            ull old = res;
            res = (res * base) % m;
            std::cout << "  бит 1: " << old << " * " << base
                      << " mod " << m << " = " << res << "\n";
        }
        base = (base * base) % m;
        exp >>= 1;
    }

    std::cout << "\nd = " << res << "\n";
    std::cout << "Проверка: " << c << " * " << res << " mod " << m
              << " = " << (c * res) % m << "\n";

    return res;
}