#include "mitm_module.hpp"
#include <iostream>
#include <iomanip>

static ull binPowMod(ull base, ull exp, ull mod) {
    ull res = 1;
    base %= mod;
    while (exp) {
        if (exp & 1) res = (res * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return res;
}

void mitmAttackDemo(ull p, ull g,
                     ull privateA, ull privateB) {
    std::cout << "\n[Задание 5] Атака посередине (MITM)\n\n";

    std::cout << "Общие параметры: p = " << p << ", g = " << g << "\n\n";

    // Шаг 1: Алиса и Боб честно вычисляют свои публичные ключи
    std::cout << "=== Честный протокол (без атаки) ===\n";
    ull pubA = binPowMod(g, privateA, p);
    ull pubB = binPowMod(g, privateB, p);

    std::cout << "Алиса: приватный a = " << privateA
              << ", публичный A = " << pubA << "\n";
    std::cout << "Боб:   приватный b = " << privateB
              << ", публичный B = " << pubB << "\n";

    ull honestSecretA = binPowMod(pubB, privateA, p);
    ull honestSecretB = binPowMod(pubA, privateB, p);

    std::cout << "Общий секрет Алисы: K = B^a = " << honestSecretA << "\n";
    std::cout << "Общий секрет Боба:  K = A^b = " << honestSecretB << "\n";
    std::cout << "Секреты совпадают: "
              << (honestSecretA == honestSecretB ? "ДА" : "НЕТ") << "\n\n";

    // Шаг 2: Атака посередине
    std::cout << "=== Атака посередине ===\n\n";
    std::cout << "Ева (злоумышленник) перехватывает канал связи.\n";
    std::cout << "Она генерирует свою пару ключей и подменяет публичные ключи.\n\n";

    // Ева генерирует свои ключи
    ull privateE_A = rand() % (p - 2) + 1;  // для связи с Алисой
    ull privateE_B = rand() % (p - 2) + 1;  // для связи с Бобом

    ull pubE_A = binPowMod(g, privateE_A, p);
    ull pubE_B = binPowMod(g, privateE_B, p);

    std::cout << "Ева (для Алисы): приватный e_a = " << privateE_A
              << ", публичный E_a = " << pubE_A << "\n";
    std::cout << "Ева (для Боба):   приватный e_b = " << privateE_B
              << ", публичный E_b = " << pubE_B << "\n\n";

    std::cout << "--- Ход атаки ---\n\n";

    std::cout << "1) Алиса отправляет Бобу свой публичный ключ A = " << pubA << "\n";
    std::cout << "   Ева перехватывает, Бобу НЕ доходит.\n";
    std::cout << "   Ева отправляет Бобу ПОДМЕННЫЙ ключ E_b = " << pubE_B << "\n\n";

    std::cout << "2) Боб отправляет Алисе свой публичный ключ B = " << pubB << "\n";
    std::cout << "   Ева перехватывает, Алисе НЕ доходит.\n";
    std::cout << "   Ева отправляет Алисе ПОДМЕННЫЙ ключ E_a = " << pubE_A << "\n\n";

    // Вычисление секретов после атаки
    ull secretA_withEva = binPowMod(pubE_A, privateA, p);
    ull secretE_withA    = binPowMod(pubA, privateE_A, p);

    ull secretB_withEva = binPowMod(pubE_B, privateB, p);
    ull secretE_withB    = binPowMod(pubB, privateE_B, p);

    std::cout << "--- Результат ---\n\n";

    std::cout << "Алиса думает, что общий секрет: K_a = E_a^a = "
              << secretA_withEva << "\n";
    std::cout << "Ева знает секрет Алисы:         K_ea = A^e_a = "
              << secretE_withA << "\n";
    std::cout << "  (совпадают: " << (secretA_withEva == secretE_withA ? "ДА" : "НЕТ") << ")\n\n";

    std::cout << "Боб думает, что общий секрет:   K_b = E_b^b = "
              << secretB_withEva << "\n";
    std::cout << "Ева знает секрет Боба:           K_eb = B^e_b = "
              << secretE_withB << "\n";
    std::cout << "  (совпадают: " << (secretB_withEva == secretE_withB ? "ДА" : "НЕТ") << ")\n\n";

    std::cout << "=== Итог атаки ===\n\n";
    std::cout << "Алиса и Боб думают, что общаются напрямую.\n";
    std::cout << "На самом деле:\n";
    std::cout << "  Алиса <--(K1=" << secretA_withEva
              << ")--> Ева <--(K2=" << secretB_withEva << ")--> Боб\n\n";
    std::cout << "Ева расшифровывает сообщение от Алисы ключом K1,\n";
    std::cout << "читает/изменяет его, шифрует ключом K2 и отправляет Бобу.\n";
    std::cout << "Обе стороны не подозревают о перехвате.\n\n";
}