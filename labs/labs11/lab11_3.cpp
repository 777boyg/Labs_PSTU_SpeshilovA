#include <iostream>
#include <queue>

using namespace std;

// Печать очереди (без разрушения)
void printQueue(queue<int> q) {
    if (q.empty()) {
        cout << "[Очередь пуста]" << endl;
        return;
    }
    cout << "[ ";
    while (!q.empty()) {
        cout << q.front() << " ";
        q.pop();
    }
    cout << "]" << endl;
}

// 1) Добавить элемент в начало очереди
queue<int> addToFront(queue<int> q, int value) {
    queue<int> temp;
    temp.push(value);
    while (!q.empty()) {
        temp.push(q.front());
        q.pop();
    }
    cout << "1) Добавлен элемент '" << value << "' в начало: ";
    printQueue(temp);
    return temp;
}

// 2) Добавить элемент в конец
queue<int> addToBack(queue<int> q, int value) {
    q.push(value);
    cout << "2) Добавлен элемент '" << value << "' в конец: ";
    printQueue(q);
    return q;
}

// 3) Добавить элемент по индексу
queue<int> addAtIndex(queue<int> q, int value, int index) {
    if (index < 0) {
        cout << "3) Ошибка: неверный индекс!" << endl;
        return q;
    }
    
    queue<int> temp;
    int currentIndex = 0;
    bool inserted = false;
    
    while (!q.empty()) {
        if (currentIndex == index && !inserted) {
            temp.push(value);
            inserted = true;
        }
        temp.push(q.front());
        q.pop();
        currentIndex++;
    }
    
    if (!inserted) {
        if (currentIndex == index) {
            temp.push(value);
            inserted = true;
        } else {
            cout << "3) Ошибка: индекс выходит за пределы очереди!" << endl;
            return temp;
        }
    }
    
    cout << "3) Добавлен элемент '" << value << "' по индексу " << index << ": ";
    printQueue(temp);
    return temp;
}

// 4) Добавить элемент перед заданным значением
queue<int> addBeforeValue(queue<int> q, int value, int targetValue) {
    queue<int> temp;
    bool found = false;
    bool inserted = false;
    
    while (!q.empty()) {
        int frontVal = q.front();
        q.pop();
        
        if (frontVal == targetValue && !inserted) {
            temp.push(value);
            inserted = true;
            found = true;
        }
        temp.push(frontVal);
    }
    
    if (!found) {
        cout << "4) Ошибка: элемент '" << targetValue << "' не найден!" << endl;
        return temp;
    }
    
    cout << "4) Добавлен элемент '" << value << "' перед '" << targetValue << "': ";
    printQueue(temp);
    return temp;
}

// 5) Добавить элемент после заданного значения
queue<int> addAfterValue(queue<int> q, int value, int targetValue) {
    queue<int> temp;
    bool found = false;
    bool inserted = false;
    
    while (!q.empty()) {
        int frontVal = q.front();
        q.pop();
        
        temp.push(frontVal);
        if (frontVal == targetValue && !inserted) {
            temp.push(value);
            inserted = true;
            found = true;
        }
    }
    
    if (!found) {
        cout << "5) Ошибка: элемент '" << targetValue << "' не найден!" << endl;
        return temp;
    }
    
    cout << "5) Добавлен элемент '" << value << "' после '" << targetValue << "': ";
    printQueue(temp);
    return temp;
}

// 6) Удалить K элементов, начиная с заданного индекса
queue<int> deleteKFromIndex(queue<int> q, int index, int k) {
    if (index < 0 || k <= 0) {
        cout << "6) Ошибка: неверные параметры!" << endl;
        return q;
    }
    
    queue<int> temp;
    int currentIndex = 0;
    int deleted = 0;
    
    while (!q.empty()) {
        int frontVal = q.front();
        q.pop();
        
        if (currentIndex >= index && deleted < k) {
            deleted++;
        } else {
            temp.push(frontVal);
        }
        currentIndex++;
    }
    
    cout << "6) Удалено " << deleted << " элементов с индекса " << index << ": ";
    printQueue(temp);
    return temp;
}

// 7) Добавить K элементов, начиная с заданного индекса
queue<int> addKFromIndex(queue<int> q, int index, int k) {
    if (index < 0 || k <= 0) {
        cout << "7) Ошибка: неверные параметры!" << endl;
        return q;
    }
    
    cout << "7) Добавление " << k << " элементов с индекса " << index << ":" << endl;
    
    for (int i = 0; i < k; i++) {
        int value;
        cout << "   Введите элемент " << i + 1 << ": ";
        cin >> value;
        q = addAtIndex(q, value, index + i);
    }
    return q;
}

// 8) Сортировка методом вставки с пошаговым выводом
// Используем динамический массив через new[] вместо vector
queue<int> insertionSort(queue<int> q) {
    if (q.empty() || q.size() == 1) {
        cout << "8) Очередь уже отсортирована или пуста." << endl;
        return q;
    }
    
    cout << "8) Сортировка методом вставки (пошаговый вывод):" << endl;
    cout << "   Исходная очередь: ";
    printQueue(q);
    
    // Выделяем динамический массив под все элементы очереди
    int n = q.size();
    int* arr = new int[n];
    
    // Извлекаем элементы из очереди в массив
    int i = 0;
    while (!q.empty()) {
        arr[i++] = q.front();
        q.pop();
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
    
    // Загружаем обратно в очередь
    queue<int> sorted;
    for (int k = 0; k < n; k++) {
        sorted.push(arr[k]);
    }
    
    // Освобождаем динамический массив
    delete[] arr;
    
    cout << "   Отсортированная очередь: ";
    printQueue(sorted);
    return sorted;
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "==========================================" << endl;
    cout << "  ДЕМОНСТРАЦИЯ РАБОТЫ С ОЧЕРЕДЬЮ (FIFO)" << endl;
    cout << "  (с использованием new[] вместо vector)" << endl;
    cout << "==========================================" << endl << endl;
    
    queue<int> q;
    
    // 1) Добавление в начало
    cout << "--- 1) Добавление элемента в начало ---" << endl;
    q = addToFront(q, 10);
    q = addToFront(q, 20);
    q = addToFront(q, 30);
    cout << endl;
    
    // 2) Добавление в конец
    cout << "--- 2) Добавление элемента в конец ---" << endl;
    q = addToBack(q, 5);
    q = addToBack(q, 1);
    cout << endl;
    
    // 3) Добавление по индексу
    cout << "--- 3) Добавление элемента по индексу ---" << endl;
    q = addAtIndex(q, 15, 2);
    q = addAtIndex(q, 25, 4);
    cout << endl;
    
    // 4) Добавление перед заданным элементом
    cout << "--- 4) Добавление элемента перед заданным ---" << endl;
    q = addBeforeValue(q, 7, 10);
    cout << endl;
    
    // 5) Добавление после заданного элемента
    cout << "--- 5) Добавление элемента после заданного ---" << endl;
    q = addAfterValue(q, 12, 10);
    cout << endl;
    
    cout << "Текущая очередь: ";
    printQueue(q);
    cout << endl;
    
    // 6) Удаление K элементов с заданного индекса
    cout << "--- 6) Удаление K элементов с заданного индекса ---" << endl;
    q = deleteKFromIndex(q, 1, 2);
    cout << endl;
    
    // 7) Добавление K элементов с заданного индекса
    cout << "--- 7) Добавление K элементов с заданного индекса ---" << endl;
    q = addKFromIndex(q, 1, 3);
    cout << endl;
    
    cout << "Текущая очередь перед сортировкой: ";
    printQueue(q);
    cout << endl;
    
    // 8) Сортировка методом вставки
    cout << "--- 8) Сортировка методом вставки ---" << endl;
    q = insertionSort(q);
    
    cout << endl << "==========================================" << endl;
    cout << "  Программа завершена." << endl;
    cout << "==========================================" << endl;
    
    return 0;
}
