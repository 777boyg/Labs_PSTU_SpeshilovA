#include <iostream>
#include <string>
#include <cstdarg>
using namespace std;

// Печать фамилии, имени и возраста
void printPerson(string surname, string name, int age = 18) {
    cout << "Фамилия: " << surname
         << ", Имя: " << name
         << ", Возраст: " << age << endl;
}
// Максимальный элемент в списке параметров
int maxElement(int count, ...) {
    va_list args;
    va_start(args, count);

    int maxVal = va_arg(args, int);          // берём первый элемент
    for (int i = 1; i < count; i++) {
        int x = va_arg(args, int);
        if (x > maxVal) maxVal = x;
    }

    va_end(args);
    return maxVal;
}
// Количество отрицательных элементов в массиве(int)
int countNegative(int arr[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (arr[i] < 0) count++;
    return count;
}
// Количество отрицательных элементов в массиве(double)
int countNegative(double arr[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (arr[i] < 0) count++;
    return count;
}

// Шаблон функции
template <typename T>
int countNegativeT(T arr[], int n) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (arr[i] < 0) count++;
    return count;
}
int main() {
    printPerson("Иванов", "Иван");          // возраст = 18 (по умолчанию)
    printPerson("Петров", "Пётр", 25);      // возраст = 25
    printPerson("Сидорова", "Анна", 30);    // возраст = 30
  
    cout << "max(3, 5, 1)= " << maxElement(3, 5, 1, 7) << endl;
    cout << "max(5, 10, -2, 8, 3)= " << maxElement(5, 10, -2, 8, 3) << endl;
    cout << "max(1, 42)= " << maxElement(1, 42) << endl;
  
    int intArr[]       = { -3, 5, -1, 0, 7, -8 };
    double doubleArr[] = { -2.5, 3.1, -0.4, 5.0, -1.2 };

    int nInt = sizeof(intArr) / sizeof(intArr[0]);
    int nDbl = sizeof(doubleArr) / sizeof(doubleArr[0]);

    cout << "Перегрузка (int): " << countNegative(intArr, nInt)    << endl;
    cout << "Перегрузка (double): " << countNegative(doubleArr, nDbl) << endl;

    cout << "Шаблон (int): " << countNegativeT(intArr, nInt)    << endl;
    cout << "Шаблон (double): " << countNegativeT(doubleArr, nDbl) << endl;
    return 0;
}
