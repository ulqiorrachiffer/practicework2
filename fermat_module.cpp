#include "fermat_module.hpp"
#include <iostream>
#include <string>

static ull binPow(ull base, ull exp, ull mod) {
    ull result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

bool isPrime(ull n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0) return false;

    ull smallPrimes[] = {
        3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37,
        41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97
    };
    for (ull d : smallPrimes) {
        if (n == d) return true;
        if (n % d == 0) return false;
    }

    ull d = n - 1;
    int s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }

    ull witnesses[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

    for (ull a : witnesses) {
        if (a >= n) continue;
        ull x = binPow(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = (x * x) % n;
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

//Алгоритм 1
ull fermatTheoremMod(ull a, ull x, ull p) {
    std::cout << "\n===== АЛГОРИТМ 1: Теорема Ферма и свойства сравнений =====\n\n";
    std::cout << "Задача: вычислить " << a << "^" << x << " mod " << p << "\n\n";

    std::cout << "--- Шаг 1: Проверка простоты модуля p = " << p << " ---\n";
    bool prime = isPrime(p);
    std::cout << "p = " << p << (prime ? " — ПРОСТОЕ" : " — СОСТАВНОЕ") << "\n";
    if (!prime) {
        std::cout << "Модуль не простой, переключаемся на бинарный метод.\n";
        return binaryExponentiationMod(a, x, p);
    }

    std::cout << "\n--- Шаг 2: Проверка условия a mod p != 0 ---\n";
    if (a % p == 0) {
        std::cout << a << " mod " << p << " = 0 => 0^x ≡ 0 mod p\nРезультат: 0\n";
        return 0;
    }
    std::cout << a << " mod " << p << " = " << (a % p) << " — условие выполнено.\n";

    std::cout << "\n--- Шаг 3: Применение теоремы Ферма ---\n";
    ull pm1 = p - 1;
    ull k = x / pm1;
    ull r = x % pm1;

    std::cout << "a^(p-1) ≡ 1 mod p\n";
    std::cout << "x = " << x << ", p-1 = " << pm1 << "\n";
    std::cout << "x = k*(p-1) + r => k = " << k << ", r = " << r << "\n";

    if (r == 0) {
        std::cout << "r = 0 => a^x ≡ 1 mod p\nРезультат: 1\n";
        return 1;
    }

    std::cout << "Степень уменьшена с " << x << " до " << r << "\n";
    ull result = binaryExponentiationMod(a % p, r, p);

    std::cout << "===== Итог (Алгоритм 1) =====\n";
    std::cout << a << "^" << x << " mod " << p << " = " << result << "\n\n";
    return result;
}

//Алгоритм 2
ull binaryExponentiationMod(ull a, ull x, ull p) {
    std::cout << "\n===== АЛГОРИТМ 2: Бинарное возведение в степень =====\n\n";
    std::cout << "Задача: вычислить " << a << "^" << x << " mod " << p << "\n\n";

    ull base = a % p;
    ull exp = x;
    ull result = 1;

    std::cout << "a' = " << a << " mod " << p << " = " << base << "\n";
    std::cout << "result = 1\n\n";

    std::cout << "Двоичное представление x = " << exp << ": ";

    if (exp == 0) {
        std::cout << "0\nСтепень 0, результат: 1\n";
        return 1;
    }

    // Двоичный вид
    std::string binary = "";
    ull temp = exp;
    while (temp) {
        binary = (char)('0' + (temp & 1)) + binary;
        temp >>= 1;
    }
    std::cout << binary << "\n\n";

    int step = 0;
    for (char bit : binary) {
        step++;
        std::cout << "Шаг " << step << " (бит=" << bit << "):\n";

        ull old = result;
        result = (result * result) % p;
        std::cout << "  квадрат: " << old << "^2 mod " << p << " = " << result << "\n";

        if (bit == '1') {
            old = result;
            result = (result * base) % p;
            std::cout << "  бит=1: " << old << " * " << base << " mod " << p << " = " << result << "\n";
        }
    }

    std::cout << "\n===== Итог (Алгоритм 2) =====\n";
    std::cout << a << "^" << x << " mod " << p << " = " << result << "\n\n";
    return result;
}