#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

// функції для безпечного введення даних

int getInt(string text, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << text;
        if (cin >> val && val >= minVal && val <= maxVal) {
            return val;
        }
        cout << "\n Помилка! Введіть ціле число від " << minVal << " до " << maxVal << ".\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

double getDouble(string text, double minVal, double maxVal, bool strict = false) {
    double val;
    while (true) {
        cout << text;
        if (cin >> val) {
            bool ok = strict ? (val > minVal && val < maxVal) : (val >= minVal && val <= maxVal);
            if (ok) return val;
        }
        cout << "\n Помилка! Введіть зрозуміле число.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// Завдання 1 (Варіант 17)
void task1() {
    cout << "\n--Завдання 1 (Варіант 17)--\n";
    double r = getDouble("Введіть радіус кіл r (r > 0): ", 0.0, 100000.0, true);
    int n = getInt("\nВведіть кількість точок n: ", 1, 1000);
    int count = 0;

    for (int i = 1; i <= n; i++) {
        cout << "\nТочка " << i << ":\n";
        double x = getDouble("  x = ", -100000.0, 100000.0);
        double y = getDouble("\n  y = ", -100000.0, 100000.0);

        // перевірка потрапляння в першу чверть 
        bool q1 = (x >= 0 && x <= r) && (y >= 0 && y <= r) && (pow(x - r, 2) + pow(y - r, 2) >= r * r);
        // перевірка потрапляння в третю чверть 
        bool q3 = (x <= 0 && x >= -r) && (y <= 0 && y >= -r) && (pow(x + r, 2) + pow(y + r, 2) >= r * r);

        if (q1 || q3) {
        count++;
           cout << "\n  -> Потрапляє\n";
        } else {
           cout << "\n  -> Не потрапляє.\n";
        }
    }
    cout << "\nЗагальна кількість точок у білій області: " << count << "\n";
}

// Завдання 2 (Варіант 10)
void task2() {
    cout << "\n--Завдання 2 (Варіант 10)--\n";
    double x = getDouble("Введіть дійсне число x (|x| < 4): ", -4.0, 4.0, true);
    int n = getInt("\nВведіть натуральне число n: ", 1, 1000);
    cout << "\n";

    double sum = 0.0;
    for (int i = 0; i <= n; i++) {
    double elem = pow(x, i + 2) / (pow(5, i) + i);
    sum += elem;

        // виведення елементів
        if ((i + 1) % 4 == 0) {
            cout << "Елемент №" << (i + 1) << " (i = " << i << "): " << elem << "\n";
        }
    }
    cout << "Сума ряду S = " << sum << "\n";
}

// --- Завдання 3 (Варіант 6) ---
void task3() {
    cout << "\n--Завдання 3 (Варіант 6)--\n";
    // виведення точності обчислень
    double e = getDouble("Введіть точність e (від 1e-20 до 1e-2): ", 0.99e-20, 1.01e-2);
    double g = 1e5;
    int m = getInt("\nВведіть крок виведення M: ", 1, 100);
    cout << "\n";

    double u = 3.0;
    double sum = 0.0;
    int n = 1;

    cout << fixed << setprecision(15);
    while (fabs(u) >= e && fabs(u) <= g) {
        sum += u;
        if (n % m == 0) {
            cout << "n = " << n << " | u_n = " << u << " | S = " << sum << "\n";
        }
        u = u * pow((double)n / (n + 1), n - 1);
        n++;
    }

    cout << "Останній елемент (n = " << n << "): u_n = " << u << "\n";

    if (fabs(u) < e) {
    cout << "Ряд збігається. Кінцева сума S = " << sum << "\n";
    } else {
    cout << "Ряд розбігається.\n";
    }
}

// --- головна функція з меню ---
int main() {
    setlocale(LC_ALL, "");
    int menu;

    do {
        cout << "\n[--МЕНЮ--]\n";
        cout << "1 - Завдання 1 (Точки у фігурі)\n";
        cout << "2 - Завдання 2 (Сума скінченного ряду)\n";
        cout << "3 - Завдання 3 (Дослідження ряду на збіжність)\n";
        cout << "0 - Вихід\n";
        menu = getInt("Ваш вибір: ", 0, 3);

        switch (menu) {
            case 1: task1(); break;
            case 2: task2(); break;
            case 3: task3(); break;
            case 0: cout << "\nВихід з програми...\n"; break;
            default: cout << "\nНевірний номер меню!\n";
        }
    } while (menu != 0);

    return 0;
}
