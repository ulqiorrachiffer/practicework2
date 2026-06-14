#include "common.hpp"
#include "fermat_module.hpp"
#include "euclid_module.hpp"
#include "inverse_euler_module.hpp"
#include "diffie_hellman_module.hpp"
#include "mitm_module.hpp"
#include "continued_fraction_module.hpp"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <limits>

using namespace std;

int main() {
    srand(time(nullptr));

    while (true) {
        cout << "\n";
        cout << "  ПРАКТИЧЕСКАЯ РАБОТА 2\n";
        cout << "  Криптографические алгоритмы\n\n";
        cout << "  1. a^x mod p (Ферма + бинарное)\n";
        cout << "  2. Расширенный Евклид (c*d ≡ 1 mod m)\n";
        cout << "  3. Обратный элемент c^(-1) mod m (Эйлер)\n";
        cout << "  4. Шифрование (Диффи-Хеллман)\n";
        cout << "  5. Атака посередине (MITM)\n";
        cout << "  6. Цепные дроби (143a + 169b = 5)\n";
        cout << "  0. Выход\n\n";
        cout << "  Выберите задание: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Неверный выбор. Введите число от 0 до 6.\n";
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: {
            cout << "\nЗадание 1: a^x mod p\n";
            cout << "Введите a, x, p: ";
            ull a, x, p;
            cin >> a >> x >> p;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
                break;
            }

            cout << "\nМетод:\n";
            cout << "  1. Теорема Ферма\n";
            cout << "  2. Бинарное возведение\n";
            cout << "  > ";
            int method;
            cin >> method;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
                break;
            }

            ull result;
            if (method == 1)
                result = fermatTheoremMod(a, x, p);
            else
                result = binaryExponentiationMod(a, x, p);

            cout << "\nРезультат: " << a << "^" << x << " mod " << p << " = " << result << "\n";
            break;
        }
        case 2: {
            cout << "\nЗадание 2: c*d ≡ 1 mod m\n";
            cout << "Введите c, m: ";
            ull c, m;
            cin >> c >> m;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
                break;
            }

            ull d = modInverseEuclid(c, m);
            cout << "\nОтвет: d = " << d << "\n";
            break;
        }
        case 3: {
            cout << "\nЗадание 3: c^(-1) mod m\n";
            cout << "Введите c, m: ";
            ull c, m;
            cin >> c >> m;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
                break;
            }

            ull d = inverseEuler(c, m);
            cout << "\nОтвет: d = " << d << "\n";
            break;
        }
        case 4: {
            cout << "\nЗадание 4: Шифрование (Диффи-Хеллман)\n\n";
            cout << "Введите p, g, приватный ключ: ";
            ull p, g, priv;
            cin >> p >> g >> priv;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
                break;
            }

            cin.ignore();
            string input, output;
            cout << "Входной файл (Enter если с консоли): ";
            getline(cin, input);
            if (!input.empty()) {
                cout << "Выходной файл: ";
                getline(cin, output);
            }

            diffieHellmanFile(input, output, p, g, priv, true);
            break;
        }
        case 5: {
            cout << "\nЗадание 5: Атака посередине\n\n";
            cout << "Введите p, g, приватный Алисы, приватный Боба: ";
            ull p, g, a, b;
            cin >> p >> g >> a >> b;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Ошибка ввода.\n";
                break;
            }

            mitmAttackDemo(p, g, a, b);
            break;
        }
        case 6: {
            cout << "\nЗадание 6: Цепные дроби\n";
            solveDiophantine(143, 169, 5);
            break;
        }
        default:
            cout << "Неверный выбор. Введите число от 0 до 6.\n";
        }
    }

    cout << "\nВыход.\n";
    return 0;
}