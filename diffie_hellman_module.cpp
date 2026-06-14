#include "diffie_hellman_module.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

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

void diffieHellmanFile(const std::string& inputFile,
                        const std::string& outputFile,
                        ull p, ull g, ull privateKey,
                        bool encrypt) {
    std::cout << "\n[Протокол Диффи-Хеллмана]\n\n";

    // Проверки
    if (p < 3) {
        std::cout << "Ошибка: p должно быть >= 3.\n";
        return;
    }
    if (g >= p || g < 2) {
        std::cout << "Ошибка: g должно быть в диапазоне [2, p-1].\n";
        return;
    }
    if (privateKey < 1 || privateKey >= p) {
        std::cout << "Ошибка: приватный ключ должен быть в [1, p-2].\n";
        return;
    }

    // Генерация публичного ключа
    std::cout << "Шаг 1: вычисление публичного ключа\n";
    std::cout << "  Параметры: p = " << p << ", g = " << g << "\n";
    std::cout << "  Приватный ключ: " << privateKey << "\n";

    ull publicKey = binPowMod(g, privateKey, p);
    std::cout << "  Публичный ключ A = g^a mod p = " << g << "^"
              << privateKey << " mod " << p << " = " << publicKey << "\n\n";

    // Ввод публичного ключа второй стороны
    ull otherPublicKey;
    std::cout << "Шаг 2: введите публичный ключ второй стороны: ";
    std::cin >> otherPublicKey;

    if (otherPublicKey >= p || otherPublicKey == 0) {
        std::cout << "Ошибка: некорректный публичный ключ.\n";
        return;
    }

    // Общий секрет
    std::cout << "\nШаг 3: вычисление общего секрета\n";
    ull sharedSecret = binPowMod(otherPublicKey, privateKey, p);
    std::cout << "  K = B^a mod p = " << otherPublicKey << "^"
              << privateKey << " mod " << p << " = " << sharedSecret << "\n";

    unsigned char cipherKey = (unsigned char)(sharedSecret % 256);
    std::cout << "  Ключ шифрования (секрет mod 256): " << (int)cipherKey << "\n\n";

    // Выбор источника данных
    std::string data;
    std::cout << "Шаг 4: источник данных\n";
    std::cout << "  1. Из файла\n";
    std::cout << "  2. Текст из консоли\n";
    std::cout << "  > ";
    int source;
    std::cin >> source;
    std::cin.ignore();

    if (source == 1) {
        std::ifstream in(inputFile, std::ios::binary);
        if (!in) {
            std::cout << "Ошибка: не могу открыть файл " << inputFile << "\n";
            return;
        }
        data.assign((std::istreambuf_iterator<char>(in)),
                     std::istreambuf_iterator<char>());
        in.close();

        if (data.empty()) {
            std::cout << "Ошибка: файл пуст.\n";
            return;
        }
        std::cout << "  Прочитано из файла: " << data.size() << " байт\n";
    } else {
        std::cout << "  Введите текст: ";
        std::getline(std::cin, data);
        if (data.empty()) {
            std::cout << "Ошибка: пустой текст.\n";
            return;
        }
        std::cout << "  Введено " << data.size() << " символов\n";
    }

    // Показываем исходный текст
    std::cout << "\n  Исходный текст: ";
    for (size_t i = 0; i < data.size() && i < 60; i++)
        std::cout << data[i];
    if (data.size() > 60) std::cout << "...";
    std::cout << "\n";

    // Шифрование XOR
    std::cout << "\nШаг 5: шифрование XOR\n";
    for (size_t i = 0; i < data.size(); i++)
        data[i] ^= cipherKey;

    // Показываем зашифрованный текст
    std::cout << "  Зашифрованный текст: ";
    for (size_t i = 0; i < data.size() && i < 60; i++)
        std::cout << data[i];
    if (data.size() > 60) std::cout << "...";
    std::cout << "\n";

    // Сохранение
    if (!outputFile.empty() && source == 1) {
        std::ofstream out(outputFile, std::ios::binary);
        out.write(data.data(), data.size());
        out.close();
        std::cout << "  Результат записан в: " << outputFile << "\n";
    }

    std::cout << "\nДля расшифровки повторите с тем же приватным ключом.\n\n";
}