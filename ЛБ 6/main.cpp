#include <iostream>
#include <limits>

using namespace std;

const int N = 50;

// введення цілого числа більше нуля
int input_positive_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value <= 0) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка" << endl;
        } else {
            return value;
        }
    }
}

// введення будь-якого  цілого числа
int input_int(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Помилка" << endl;
        } else {
            return value;
        }
    }
}

// введення розміру та елементів масиву
void input_array(int in_arr[N], int& in_n) {
    do {
        in_n = input_positive_int("Введіть розмір масиву (від 1 до 50): ");
        if (in_n > N) {
            cout << "Помилка" << N << "!" << endl;
        }
    } while (in_n > N);

    cout << "Введіть елементи масиву:" << endl;
    for (int i = 0; i < in_n; i++) {
        cout << "arr[" << i << "] = ";
        in_arr[i] = input_int("");
    }
}

// виведення масиву
void output_array(const int out_arr[N], const int out_n) {
    cout << "Елементи масиву: " << endl;
    for (int i = 0; i < out_n; i++) {
        cout << out_arr[i] << " ";
    }
    cout << endl;
}

// підрахунок ділянок зростання завдання 1
int count_increasing_segments(const int arr[N], const int n) {
    int count = 0;
    bool in_segment = false;

    for (int i = 1; i < n; i++) {
        if (arr[i] > arr[i - 1]) {
            if (!in_segment) {
                count++;
                in_segment = true;
            }
        } else {
            in_segment = false;
        }
    }
    return count;
}

// завдання 1 
void task_array_37() {
    
    int array[N]; // масив
    int n, K;     // кількість елементів

    // введення масиву
    input_array(array, n);
    // виведення масиву
    output_array(array, n);
    // підрахунок та виведення результату
    K = count_increasing_segments(array, n);
    cout << "Кількість ділянок зростання: " << K << endl;
}

// перестановка елемента на своє місце
void sort_first_element(int arr[N], const int n) {
    int first = arr[0];
    int i = 1;

    while (i < n && arr[i] < first) {
        arr[i - 1] = arr[i];
        i++;
    }
    arr[i - 1] = first;
}

// завдання 2
void task_array_87() {
    
    int array[N]; // масив
    int n;        // кількість елементів

    // введення масиву
    input_array(array, n);
    // виведення масиву
    output_array(array, n);
    // перетворення масиву
    sort_first_element(array, n);
    // виведення іншого масиву
    cout << "Змінений масив:" << endl;
    output_array(array, n);
}

int main() {
    int choice;

    do {
        cout << "\n[---МЕНЮ---]" << endl;
        cout << "1 - Завдання 1 (Array37)" << endl;
        cout << "2 - Завдання 2 (Array87)" << endl;
        cout << "0 - Вихід" << endl;
        choice = input_int("Вибрати завдання: ");

        switch (choice) {
            case 1:
                task_array_37();
                break;
            case 2:
                task_array_87();
                break;
            case 0:
                cout << "Вихід" << endl;
                break;
            default:
                cout << "Помилка" << endl;
        }
    } while (choice != 0);

    return 0;
}
