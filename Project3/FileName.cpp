#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <Windows.h>

using namespace std;

// 🔹 Лінійна рекурсія (арифметична прогресія)
int ap_linear(int a1, int d, int n) {
    if (n == 1) return a1;
    return ap_linear(a1, d, n - 1) + d;
}

// 🔹 Хвостова рекурсія (арифметична прогресія)
int ap_tail(int a1, int d, int n, int current = 1, int value = 0) {
    if (current == 1) value = a1;
    if (current == n) return value;
    return ap_tail(a1, d, n, current + 1, value + d);
}

// 🔹 Сума арифметичної прогресії
int sum_ap(int a1, int d, int n) {
    if (n == 1) return a1;
    return sum_ap(a1, d, n - 1) + ap_linear(a1, d, n);
}

// 🔹 Сума натуральних чисел
int sum_natural(int n) {
    if (n == 1) return 1;
    return n + sum_natural(n - 1);
}

// 🔹 Сума цифр числа
int sum_digits(int n) {
    if (n == 0) return 0;
    return n % 10 + sum_digits(n / 10);
}

// 🔹 Merge для сортування
void merge(vector<int>& arr, int l, int m, int r) {
    vector<int> temp;
    int i = l, j = m + 1;
    while (i <= m && j <= r) {
        if (arr[i] < arr[j]) temp.push_back(arr[i++]);
        else temp.push_back(arr[j++]);
    }
    while (i <= m) temp.push_back(arr[i++]);
    while (j <= r) temp.push_back(arr[j++]);
    for (int k = 0; k < temp.size(); k++) arr[l + k] = temp[k];
}

// 🔹 Merge sort
void merge_sort(vector<int>& arr, int l, int r) {
    if (l >= r) return;
    int m = (l + r) / 2;
    merge_sort(arr, l, m);
    merge_sort(arr, m + 1, r);
    merge(arr, l, m, r);
}

// 🔹 Перемішування масиву
void shuffle_array(vector<int>& arr) {
    random_device rd;
    mt19937 g(rd());
    shuffle(arr.begin(), arr.end(), g);
}

// 🔹 Головна програма
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    int n, a1, d;

    // 🔹 Перевірка, щоб n <= 100
    do {
        cout << "Введіть N (<=100): ";
        cin >> n;
        if (n > 100 || n <= 0) cout << "Помилка! N повинно бути від 1 до 100.\n";
    } while (n > 100 || n <= 0);

    cout << "Введіть перший член (a1): ";
    cin >> a1;
    cout << "Введіть різницю (d): ";
    cin >> d;

    vector<int> arr_linear(n);
    vector<int> arr_tail(n);

    // 🔹 Заповнення масивів
    for (int i = 0; i < n; i++) {
        arr_linear[i] = ap_linear(a1, d, i + 1);
        arr_tail[i] = ap_tail(a1, d, i + 1);
    }

    // 🔹 Вивід обох масивів
    cout << "\nМасив (лінійна рекурсія):\n";
    for (int x : arr_linear) cout << x << " ";
    cout << "\nМасив (хвостова рекурсія):\n";
    for (int x : arr_tail) cout << x << " ";
    cout << endl;

    // 🔹 Перемішування
    shuffle_array(arr_linear);
    shuffle_array(arr_tail);

    cout << "\nПеремішаний масив (лінійна):\n";
    for (int x : arr_linear) cout << x << " ";
    cout << "\nПеремішаний масив (хвостова):\n";
    for (int x : arr_tail) cout << x << " ";
    cout << endl;

    // 🔹 Сортування
    merge_sort(arr_linear, 0, n - 1);
    merge_sort(arr_tail, 0, n - 1);

    cout << "\nВідсортований масив (лінійна):\n";
    for (int x : arr_linear) cout << x << " ";
    cout << "\nВідсортований масив (хвостова):\n";
    for (int x : arr_tail) cout << x << " ";
    cout << endl;

    // 🔹 Сума прогресії
    int sum = sum_ap(a1, d, n);
    cout << "\nСума арифметичної прогресії: " << sum << endl;

    // 🔹 Сума натурального числа
    int k;
    cout << "\nВведіть натуральне число: ";
    cin >> k;
    cout << "Сума 1.." << k << " = " << sum_natural(k) << endl;

    // 🔹 Сума цифр числа
    int m;
    cout << "\nВведіть натуральне число для суми цифр: ";
    cin >> m;
    cout << "Сума цифр числа " << m << " = " << sum_digits(m) << endl;

    return 0;
}