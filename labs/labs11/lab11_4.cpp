#include <iostream>
#include <stack>

using namespace std;

// Печать стека (без разрушения)
// Стек печатается от вершины к основанию (как он реально устроен)
void printStack(stack<int> s) {
    if (s.empty()) {
        cout << "[Стек пуст]" << endl;
        return;
    }
    cout << "[ ";
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << "] (вершина слева)" << endl;
}

// Вспомогательная функция: получить элемент по индексу (0 = вершина)
// Стек не поддерживает индексацию, поэтому извлекаем элементы
int getAtIndex(stack<int> s, int index) {
    for (int i = 0; i < index; i++) {
        if (s.empty()) return -1; // ошибка
        s.pop();
    }
    return s.empty() ? -1 : s.top();
}

// 1) Добавить элемент в начало (на вершину стека)
// Для стека "начало" — это вершина (top). Это стандартная операция push.
stack<int> addToFront(stack<int> s, int value) {
    s.push(value);
    cout << "1) Добавлен элемент '" << value << "' в начало (на вершину): ";
    printStack(s);
    return s;
}

// 2) Добавить элемент в конец (в основание стека)
// Стандартный стек добавляет только на вершину.
// Чтобы добавить в основание, переливаем все элементы во временный стек.
stack<int> addToBack(stack<int> s, int value) {
    stack<int> temp;
    
    // Переливаем все элементы из s в temp (порядок инвертируется)
    while (!s.empty()) {
        temp.push(s.top());
        s.pop();
    }
    
    // Кладём новый элемент в основание (сейчас temp пуст, s пуст)
    s.push(value);
    
    // Возвращаем старые элементы обратно
    while (!temp.empty()) {
        s.push(temp.top());
        temp.pop();
    }
    
    cout << "2) Добавлен элемент '" << value << "' в конец (в основание): ";
    printStack(s);
    return s;
}

// 3) Добавить элемент по индексу (0 = вершина)
stack<int> addAtIndex(stack<int> s, int value, int index) {
    if (index < 0) {
        cout << "3) Ошибка: неверный индекс!" << endl;
        return s;
    }
    
    stack<int> temp;
    int currentIndex = 0;
    bool inserted = false;
    
    // Извлекаем элементы, пока не дойдём до индекса
    while (!s.empty() && currentIndex < index) {
        temp.push(s.top());
        s.pop();
        currentIndex++;
    }
    
    if (currentIndex < index) {
        cout << "3) Ошибка: индекс выходит за пределы стека!" << endl;
        // Возвращаем элементы обратно
        while (!temp.empty()) {
            s.push(temp.top());
            temp.pop();
        }
        return s;
    }
    
    // Вставляем новый элемент
    s.push(value);
    
    // Возвращаем извлечённые элементы обратно
    while (!temp.empty()) {
        s.push(temp.top());
        temp.pop();
    }
    
    cout << "3) Добавлен элемент '" << value << "' по индексу " << index << ": ";
    printStack(s);
    return s;
}

// 4) Добавить элемент перед заданным значением
// "Перед" в стеке — это ближе к вершине (выше по стеку).
// Ищем targetValue, и вставляем value непосредственно над ним.
stack<int> addBeforeValue(stack<int> s, int value, int targetValue) {
    if (s.empty()) {
        cout << "4) Ошибка: стек пуст!" << endl;
        return s;
    }
    
    stack<int> temp;
    bool found = false;
    
    // Ищем targetValue, извлекая элементы
    while (!s.empty()) {
        int topVal = s.top();
        s.pop();
        
        if (topVal == targetValue && !found) {
            // Нашли targetValue. Вставляем value НАД ним (перед ним к вершине)
            temp.push(value);  // value окажется над targetValue
            found = true;
        }
        temp.push(topVal);
    }
    
    if (!found) {
        cout << "4) Ошибка: элемент '" << targetValue << "' не найден!" << endl;
    } else {
        cout << "4) Добавлен элемент '" << value << "' перед '" << targetValue << "': ";
    }
    
    // Возвращаем элементы обратно (порядок восстановится)
    while (!temp.empty()) {
        s.push(temp.top());
        temp.pop();
    }
    
    printStack(s);
    return s;
}

// 5) Добавить элемент после заданного значения
// "После" в стеке — это ближе к основанию (ниже по стеку).
// Ищем targetValue, и вставляем value непосредственно под ним.
stack<int> addAfterValue(stack<int> s, int value, int targetValue) {
    if (s.empty()) {
        cout << "5) Ошибка: стек пуст!" << endl;
        return s;
    }
    
    stack<int> temp;
    bool found = false;
    
    while (!s.empty()) {
        int topVal = s.top();
        s.pop();
        
        temp.push(topVal);
        if (topVal == targetValue && !found) {
            // Нашли targetValue. Вставляем value ПОД ним (после него к основанию)
            temp.push(value);  // value окажется под targetValue
            found = true;
        }
    }
    
    if (!found) {
        cout << "5) Ошибка: элемент '" << targetValue << "' не найден!" << endl;
    } else {
        cout << "5) Добавлен элемент '" << value << "' после '" << targetValue << "': ";
    }
    
    while (!temp.empty()) {
        s.push(temp.top());
        temp.pop();
    }
    
    printStack(s);
    return s;
}

// 6) Удалить K элементов, начиная с заданного индекса (0 = вершина)
stack<int> deleteKFromIndex(stack<int> s, int index, int k) {
    if (s.empty()) {
        cout << "6) Ошибка: стек пуст!" << endl;
        return s;
    }
    
    if (index < 0 || k <= 0) {
        cout << "6) Ошибка: неверные параметры!" << endl;
        return s;
    }
    
    stack<int> temp;
    int currentIndex = 0;
    int deleted = 0;
    
    // Извлекаем элементы до индекса
    while (!s.empty() && currentIndex < index) {
        temp.push(s.top());
        s.pop();
        currentIndex++;
    }
    
    if (currentIndex < index) {
        cout << "6) Ошибка: индекс выходит за пределы стека!" << endl;
        while (!temp.empty()) {
            s.push(temp.top());
            temp.pop();
        }
        return s;
    }
    
    // Удаляем k элементов
    while (!s.empty() && deleted < k) {
        s.pop();
        deleted++;
    }
    
    // Возвращаем извлечённые элементы обратно
    while (!temp.empty()) {
        s.push(temp.top());
        temp.pop();
    }
    
    cout << "6) Удалено " << deleted << " элементов с индекса " << index << ": ";
    printStack(s);
    return s;
}

// 7) Добавить K элементов, начиная с заданного индекса
stack<int> addKFromIndex(stack<int> s, int index, int k) {
    if (index < 0 || k <= 0) {
        cout << "7) Ошибка: неверные параметры!" << endl;
        return s;
    }
    
    cout << "7) Добавление " << k << " элементов с индекса " << index << ":" << endl;
    
    for (int i = 0; i < k; i++) {
        int value;
        cout << "   Введите элемент " << i + 1 << ": ";
        cin >> value;
        s = addAtIndex(s, value, index + i);
    }
    return s;
}

// 8) Сортировка методом вставки с пошаговым выводом
// Стек не поддерживает произвольный доступ, поэтому извлекаем
// элементы в динамический массив (new[]), сортируем вставками
// с пошаговым выводом и загружаем обратно в стек.
stack<int> insertionSort(stack<int> s) {
    if (s.empty() || s.size() == 1) {
        cout << "8) Стек уже отсортирован или пуст." << endl;
        return s;
    }
    
    cout << "8) Сортировка методом вставки (пошаговый вывод):" << endl;
    cout << "   Исходный стек: ";
    printStack(s);
    
    // Выделяем динамический массив под все элементы стека
    int n = s.size();
    int* arr = new int[n];
    
    // Извлекаем элементы из стека в массив
    // Внимание: стек извлекается от вершины к основанию,
    // поэтому arr[0] = вершина, arr[n-1] = основание.
    // Для удобства сортировки развернём порядок:
    // arr[0] = основание, arr[n-1] = вершина.
    int i = n - 1;
    while (!s.empty()) {
        arr[i--] = s.top();
        s.pop();
    }
    
    // Сортировка вставками с пошаговым выводом
    for (int step = 1; step < n; step++) {
        int key = arr[step];
        int j = step - 1;
        
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
        
        cout << "   Шаг " << step << " (вставлен элемент '" << key << "'): [ ";
        for (int k = 0; k < n; k++) {
            cout << arr[k] << " ";
        }
        cout << "]" << endl;
    }
    
    // Загружаем обратно в стек
    // arr[0] = основание, arr[n-1] = вершина
    // Поэтому загружаем с конца, чтобы arr[0] оказался в основании
    stack<int> sorted;
    for (int k = 0; k < n; k++) {
        sorted.push(arr[k]);
    }
    
    // Освобождаем динамический массив
    delete[] arr;
    
    cout << "   Отсортированный стек: ";
    printStack(sorted);
    return sorted;
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "==========================================" << endl;
    cout << "  ДЕМОНСТРАЦИЯ РАБОТЫ СО СТЕКОМ (LIFO)" << endl;
    cout << "==========================================" << endl << endl;
    
    stack<int> s;
    
    // 1) Добавление в начало (на вершину)
    cout << "--- 1) Добавление элемента в начало (на вершину) ---" << endl;
    s = addToFront(s, 10);
    s = addToFront(s, 20);
    s = addToFront(s, 30);
    cout << endl;
    
    // 2) Добавление в конец (в основание)
    cout << "--- 2) Добавление элемента в конец (в основание) ---" << endl;
    s = addToBack(s, 5);
    s = addToBack(s, 1);
    cout << endl;
    
    // 3) Добавление по индексу
    cout << "--- 3) Добавление элемента по индексу ---" << endl;
    s = addAtIndex(s, 15, 2);
    s = addAtIndex(s, 25, 4);
    cout << endl;
    
    // 4) Добавление перед заданным элементом
    cout << "--- 4) Добавление элемента перед заданным ---" << endl;
    s = addBeforeValue(s, 7, 10);
    cout << endl;
    
    // 5) Добавление после заданного элемента
    cout << "--- 5) Добавление элемента после заданного ---" << endl;
    s = addAfterValue(s, 12, 10);
    cout << endl;
    
    cout << "Текущий стек: ";
    printStack(s);
    cout << endl;
    
    // 6) Удаление K элементов с заданного индекса
    cout << "--- 6) Удаление K элементов с заданного индекса ---" << endl;
    s = deleteKFromIndex(s, 1, 2);
    cout << endl;
    
    // 7) Добавление K элементов с заданного индекса
    cout << "--- 7) Добавление K элементов с заданного индекса ---" << endl;
    s = addKFromIndex(s, 1, 3);
    cout << endl;
    
    cout << "Текущий стек перед сортировкой: ";
    printStack(s);
    cout << endl;
    
    // 8) Сортировка методом вставки
    cout << "--- 8) Сортировка методом вставки ---" << endl;
    s = insertionSort(s);
    
    cout << endl << "==========================================" << endl;
    cout << "  Программа завершена." << endl;
    cout << "==========================================" << endl;
    
    return 0;
}
