#include "Money.h"
#include <iostream>
#include <Windows.h>
#include <stdexcept>

using namespace std;

struct DummyPack { LongLong h; unsigned char k; };

#pragma pack(push, 1)
struct DummyPack1 { LongLong h; unsigned char k; };
#pragma pack(pop)

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "Розмір класу БЕЗ #pragma pack(1): " << sizeof(DummyPack) << " bytes" << endl;
    cout << "Розмір класу З #pragma pack(1): " << sizeof(DummyPack1) << " bytes\n" << endl;

    try {
        Money m1, m2;
        cout << "--- Initialize Money 1 ---" << endl;
        cin >> m1;

        cout << "\n--- Initialize Money 2 ---" << endl;
        cin >> m2;

        cout << "\n--- Арифметичні операції ---" << endl;
        cout << "Addition (m1 + m2): " << m1 + m2 << endl;

        cout << "Division 1 (Сума / Суму): " << m1 / m2 << " (коефіцієнт)" << endl;
        cout << "Division 2 (Сума / 2.0): " << m1 / 2.0 << " (нова сума)" << endl;

        cout << "\n--- Демонстрація Винятків ---" << endl;

        cout << "Спроба встановити 150 копійок:" << endl;
        m1.setKopeck(150);

        cout << "Цей текст ніколи не виведеться" << endl;

    }
    catch (const invalid_argument& e) {
        cerr << "\n[Помилка даних]: " << e.what() << endl;
    }
    catch (const runtime_error& e) {
        cerr << "\n[Математична помилка]: " << e.what() << endl;
    }
    catch (...) {
        cerr << "\n[Невідома помилка]" << endl;
    }

    return 0;
}