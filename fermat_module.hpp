#ifndef FERMAT_MODULE_HPP
#define FERMAT_MODULE_HPP

#include "common.hpp"
#include <string>

// Проверка простоты числа
bool isPrime(ull n);

// Алгоритм 1: через теорему Ферма и свойства сравнений
ull fermatTheoremMod(ull a, ull x, ull p);

// Алгоритм 2: бинарное возведение в степень
ull binaryExponentiationMod(ull a, ull x, ull p);

#endif