#include <iostream>
#include <string>

using namespace std;

// Структура узла двусвязного списка
struct Node {
    int data;
    Node* next;
    Node* prev;
};

// Создание нового узла
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;
    newNode->prev = nullptr;
    return newNode;
}

// Печать списка (слева направо)
void printList(Node* head) {
    if (head == nullptr) {
        cout << "[Список пуст]" << endl;
        return;
    }
    Node* current = head;
    cout << "[ ";
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << "]" << endl;
}

// Печать списка в обратном порядке (справа налево)
void printListReverse(Node* head) {
    if (head == nullptr) {
        cout << "[Список пуст]" << endl;
        return;
    }
    // Идём до хвоста
    Node* tail = head;
    while (tail->next != nullptr) {
        tail = tail->next;
    }
    // Печатаем в обратном порядке
    cout << "[ ";
    while (tail != nullptr) {
        cout << tail->data << " ";
        tail = tail->prev;
    }
    cout << "]" << endl;
}

// Освобождение памяти
void freeList(Node* head) {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// 1) Добавить элемент в начало
Node* addToFront(Node* head, int value) {
    Node* newNode = createNode(value);
    newNode->next = head;
    if (head != nullptr) {
        head->prev = newNode;
    }
    cout << "1) Добавлен элемент '" << value << "' в начало: ";
    printList(newNode);
    return newNode;
}

// 2) Добавить элемент в конец
Node* addToBack(Node* head, int value) {
    Node* newNode = createNode(value);
    if (head == nullptr) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
        newNode->prev = current;
    }
    cout << "2) Добавлен элемент '" << value << "' в конец: ";
    printList(head);
    return head;
}

// 3) Добавить элемент по индексу
Node* addAtIndex(Node* head, int value, int index) {
    if (index < 0) {
        cout << "3) Ошибка: неверный индекс!" << endl;
        return head;
    }
    
    Node* newNode = createNode(value);
    
    if (index == 0) {
        newNode->next = head;
        if (head != nullptr) {
            head->prev = newNode;
        }
        cout << "3) Добавлен элемент '" << value << "' по индексу 0: ";
        printList(newNode);
        return newNode;
    }
    
    Node* current = head;
    int currentIndex = 0;
    
    while (current != nullptr && currentIndex < index - 1) {
        current = current->next;
        currentIndex++;
    }
    
    if (current == nullptr) {
        cout << "3) Ошибка: индекс выходит за пределы списка!" << endl;
        delete newNode;
        return head;
    }
    
    newNode->next = current->next;
    newNode->prev = current;
    if (current->next != nullptr) {
        current->next->prev = newNode;
    }
    current->next = newNode;
    
    cout << "3) Добавлен элемент '" << value << "' по индексу " << index << ": ";
    printList(head);
    return head;
}

// 4) Добавить элемент перед заданным значением
Node* addBeforeValue(Node* head, int value, int targetValue) {
    if (head == nullptr) {
        cout << "4) Ошибка: список пуст!" << endl;
        return head;
    }
    
    Node* current = head;
    while (current != nullptr && current->data != targetValue) {
        current = current->next;
    }
    
    if (current == nullptr) {
        cout << "4) Ошибка: элемент '" << targetValue << "' не найден!" << endl;
        return head;
    }
    
    Node* newNode = createNode(value);
    newNode->next = current;
    newNode->prev = current->prev;
    
    if (current->prev != nullptr) {
        current->prev->next = newNode;
    } else {
        head = newNode;  // вставка перед головой
    }
    current->prev = newNode;
    
    cout << "4) Добавлен элемент '" << value << "' перед '" << targetValue << "': ";
    printList(head);
    return head;
}

// 5) Добавить элемент после заданного значения
Node* addAfterValue(Node* head, int value, int targetValue) {
    if (head == nullptr) {
        cout << "5) Ошибка: список пуст!" << endl;
        return head;
    }
    
    Node* current = head;
    while (current != nullptr && current->data != targetValue) {
        current = current->next;
    }
    
    if (current == nullptr) {
        cout << "5) Ошибка: элемент '" << targetValue << "' не найден!" << endl;
        return head;
    }
    
    Node* newNode = createNode(value);
    newNode->next = current->next;
    newNode->prev = current;
    
    if (current->next != nullptr) {
        current->next->prev = newNode;
    }
    current->next = newNode;
    
    cout << "5) Добавлен элемент '" << value << "' после '" << targetValue << "': ";
    printList(head);
    return head;
}

// 6) Удалить K элементов, начиная с заданного индекса
Node* deleteKFromIndex(Node* head, int index, int k) {
    if (head == nullptr) {
        cout << "6) Ошибка: список пуст!" << endl;
        return head;
    }
    
    if (index < 0 || k <= 0) {
        cout << "6) Ошибка: неверные параметры!" << endl;
        return head;
    }
    
    // Находим узел с индексом index
    Node* current = head;
    int currentIndex = 0;
    
    while (current != nullptr && currentIndex < index) {
        current = current->next;
        currentIndex++;
    }
    
    if (current == nullptr) {
        cout << "6) Ошибка: индекс выходит за пределы списка!" << endl;
        return head;
    }
    
    // Удаляем k узлов, начиная с current
    for (int i = 0; i < k && current != nullptr; i++) {
        Node* nextNode = current->next;
        Node* prevNode = current->prev;
        
        if (prevNode != nullptr) {
            prevNode->next = nextNode;
        } else {
            head = nextNode;  // удаляем голову
        }
        
        if (nextNode != nullptr) {
            nextNode->prev = prevNode;
        }
        
        delete current;
        current = nextNode;
    }
    
    cout << "6) Удалено " << k << " элементов с индекса " << index << ": ";
    printList(head);
    return head;
}

// 7) Добавить K элементов, начиная с заданного индекса
Node* addKFromIndex(Node* head, int index, int k) {
    if (index < 0 || k <= 0) {
        cout << "7) Ошибка: неверные параметры!" << endl;
        return head;
    }
    
    cout << "7) Добавление " << k << " элементов с индекса " << index << ":" << endl;
    
    for (int i = 0; i < k; i++) {
        int value;
        cout << "   Введите элемент " << i + 1 << ": ";
        cin >> value;
        head = addAtIndex(head, value, index + i);
    }
    return head;
}

// 8) Сортировка методом вставки с пошаговым выводом
Node* insertionSort(Node* head) {
    if (head == nullptr || head->next == nullptr) {
        cout << "8) Список уже отсортирован или пуст." << endl;
        return head;
    }
    
    cout << "8) Сортировка методом вставки (пошаговый вывод):" << endl;
    cout << "   Исходный список: ";
    printList(head);
    
    Node* sorted = nullptr;
    Node* current = head;
    int step = 1;
    
    while (current != nullptr) {
        Node* next = current->next;
        current->next = nullptr;
        current->prev = nullptr;
        
        // Вставка в отсортированный список (он тоже двусвязный)
        if (sorted == nullptr || current->data < sorted->data) {
            current->next = sorted;
            if (sorted != nullptr) {
                sorted->prev = current;
            }
            sorted = current;
        } else {
            Node* temp = sorted;
            while (temp->next != nullptr && temp->next->data < current->data) {
                temp = temp->next;
            }
            current->next = temp->next;
            current->prev = temp;
            if (temp->next != nullptr) {
                temp->next->prev = current;
            }
            temp->next = current;
        }
        
        cout << "   Шаг " << step << " (вставлен элемент '" << current->data << "'): [ ";
        Node* printer = sorted;
        while (printer != nullptr) {
            cout << printer->data << " ";
            printer = printer->next;
        }
        cout << "]" << endl;
        
        current = next;
        step++;
    }
    
    cout << "   Отсортированный список: ";
    printList(sorted);
    return sorted;
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "==========================================" << endl;
    cout << "  ДЕМОНСТРАЦИЯ РАБОТЫ ДВУНАПРАВЛЕННОГО СПИСКА" << endl;
    cout << "==========================================" << endl << endl;
    
    Node* head = nullptr;
    
    // 1) Добавление в начало
    cout << "--- 1) Добавление элемента в начало ---" << endl;
    head = addToFront(head, 10);
    head = addToFront(head, 20);
    head = addToFront(head, 30);
    cout << endl;
    
    // 2) Добавление в конец
    cout << "--- 2) Добавление элемента в конец ---" << endl;
    head = addToBack(head, 5);
    head = addToBack(head, 1);
    cout << endl;
    
    // 3) Добавление по индексу
    cout << "--- 3) Добавление элемента по индексу ---" << endl;
    head = addAtIndex(head, 15, 2);
    head = addAtIndex(head, 25, 4);
    cout << endl;
    
    // 4) Добавление перед заданным элементом
    cout << "--- 4) Добавление элемента перед заданным ---" << endl;
    head = addBeforeValue(head, 7, 10);
    cout << endl;
    
    // 5) Добавление после заданного элемента
    cout << "--- 5) Добавление элемента после заданного ---" << endl;
    head = addAfterValue(head, 12, 10);
    cout << endl;
    
    cout << "Текущий список (прямой порядок): ";
    printList(head);
    cout << "Текущий список (обратный порядок): ";
    printListReverse(head);
    cout << endl;
    
    // 6) Удаление K элементов с заданного индекса
    cout << "--- 6) Удаление K элементов с заданного индекса ---" << endl;
    head = deleteKFromIndex(head, 1, 2);
    cout << endl;
    
    // 7) Добавление K элементов с заданного индекса
    cout << "--- 7) Добавление K элементов с заданного индекса ---" << endl;
    head = addKFromIndex(head, 1, 3);
    cout << endl;
    
    cout << "Текущий список перед сортировкой: ";
    printList(head);
    cout << endl;
    
    // 8) Сортировка методом вставки
    cout << "--- 8) Сортировка методом вставки ---" << endl;
    head = insertionSort(head);
    
    cout << "Отсортированный список (обратный порядок): ";
    printListReverse(head);
    
    // Освобождение памяти
    freeList(head);
    
    cout << endl << "==========================================" << endl;
    cout << "  Программа завершена." << endl;
    cout << "==========================================" << endl;
    
    return 0;
}
