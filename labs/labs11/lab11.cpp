#include <iostream>
#include <string>

using namespace std;

// Структура узла списка (тип int)
struct Node {
    int data;
    Node* next;
    
    Node(int value) : data(value), next(nullptr) {}
};

// Класс однонаправленного списка
class LinkedList {
private:
    Node* head;
    
public:
    LinkedList() : head(nullptr) {}
    
    ~LinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
    
    // Печать списка
    void print() const {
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
    
    // 1) Добавить элемент в начало
    void addToFront(int value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        cout << "1) Добавлен элемент '" << value << "' в начало: ";
        print();
    }
    
    // 2) Добавить элемент в конец
    void addToBack(int value) {
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
        } else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        cout << "2) Добавлен элемент '" << value << "' в конец: ";
        print();
    }
    
    // 3) Добавить элемент по индексу
    void addAtIndex(int value, int index) {
        if (index < 0) {
            cout << "3) Ошибка: неверный индекс!" << endl;
            return;
        }
        
        Node* newNode = new Node(value);
        
        if (index == 0) {
            newNode->next = head;
            head = newNode;
            cout << "3) Добавлен элемент '" << value << "' по индексу 0: ";
            print();
            return;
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
            return;
        }
        
        newNode->next = current->next;
        current->next = newNode;
        cout << "3) Добавлен элемент '" << value << "' по индексу " << index << ": ";
        print();
    }
    
    // 4) Добавить элемент перед заданным значением
    void addBeforeValue(int value, int targetValue) {
        if (head == nullptr) {
            cout << "4) Ошибка: список пуст!" << endl;
            return;
        }
        
        Node* newNode = new Node(value);
        
        if (head->data == targetValue) {
            newNode->next = head;
            head = newNode;
            cout << "4) Добавлен элемент '" << value << "' перед '" << targetValue << "': ";
            print();
            return;
        }
        
        Node* current = head;
        while (current->next != nullptr && current->next->data != targetValue) {
            current = current->next;
        }
        
        if (current->next == nullptr) {
            cout << "4) Ошибка: элемент '" << targetValue << "' не найден!" << endl;
            delete newNode;
            return;
        }
        
        newNode->next = current->next;
        current->next = newNode;
        cout << "4) Добавлен элемент '" << value << "' перед '" << targetValue << "': ";
        print();
    }
    
    // 5) Добавить элемент после заданного значения
    void addAfterValue(int value, int targetValue) {
        if (head == nullptr) {
            cout << "5) Ошибка: список пуст!" << endl;
            return;
        }
        
        Node* current = head;
        while (current != nullptr && current->data != targetValue) {
            current = current->next;
        }
        
        if (current == nullptr) {
            cout << "5) Ошибка: элемент '" << targetValue << "' не найден!" << endl;
            return;
        }
        
        Node* newNode = new Node(value);
        newNode->next = current->next;
        current->next = newNode;
        cout << "5) Добавлен элемент '" << value << "' после '" << targetValue << "': ";
        print();
    }
    
    // 6) Удалить K элементов, начиная с заданного индекса
    void deleteKFromIndex(int index, int k) {
        if (head == nullptr) {
            cout << "6) Ошибка: список пуст!" << endl;
            return;
        }
        
        if (index < 0 || k <= 0) {
            cout << "6) Ошибка: неверные параметры!" << endl;
            return;
        }
        
        if (index == 0) {
            for (int i = 0; i < k && head != nullptr; i++) {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
            cout << "6) Удалено " << k << " элементов с индекса " << index << ": ";
            print();
            return;
        }
        
        Node* current = head;
        int currentIndex = 0;
        
        while (current != nullptr && currentIndex < index - 1) {
            current = current->next;
            currentIndex++;
        }
        
        if (current == nullptr || current->next == nullptr) {
            cout << "6) Ошибка: индекс выходит за пределы списка!" << endl;
            return;
        }
        
        for (int i = 0; i < k && current->next != nullptr; i++) {
            Node* temp = current->next;
            current->next = temp->next;
            delete temp;
        }
        
        cout << "6) Удалено " << k << " элементов с индекса " << index << ": ";
        print();
    }
    
    // 7) Добавить K элементов, начиная с заданного индекса
    void addKFromIndex(int index, int k) {
        if (index < 0 || k <= 0) {
            cout << "7) Ошибка: неверные параметры!" << endl;
            return;
        }
        
        cout << "7) Добавление " << k << " элементов с индекса " << index << ":" << endl;
        
        for (int i = 0; i < k; i++) {
            int value;
            cout << "   Введите элемент " << i + 1 << ": ";
            cin >> value;
            addAtIndex(value, index + i);
        }
    }
    
    // 8) Сортировка методом вставки с пошаговым выводом
    void insertionSort() {
        if (head == nullptr || head->next == nullptr) {
            cout << "8) Список уже отсортирован или пуст." << endl;
            return;
        }
        
        cout << "8) Сортировка методом вставки (пошаговый вывод):" << endl;
        cout << "   Исходный список: ";
        print();
        
        Node* sorted = nullptr;
        Node* current = head;
        int step = 1;
        
        while (current != nullptr) {
            Node* next = current->next;
            current->next = nullptr;
            
            if (sorted == nullptr || current->data < sorted->data) {
                current->next = sorted;
                sorted = current;
            } else {
                Node* temp = sorted;
                while (temp->next != nullptr && temp->next->data < current->data) {
                    temp = temp->next;
                }
                current->next = temp->next;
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
        
        head = sorted;
        cout << "   Отсортированный список: ";
        print();
    }
    
    // Получить значение по индексу
    int getAtIndex(int index) const {
        Node* current = head;
        int currentIndex = 0;
        
        while (current != nullptr && currentIndex < index) {
            current = current->next;
            currentIndex++;
        }
        
        if (current == nullptr) {
            throw runtime_error("Индекс выходит за пределы списка!");
        }
        
        return current->data;
    }
    
    // Получить размер списка
    int size() const {
        int count = 0;
        Node* current = head;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        return count;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    
    cout << "==========================================" << endl;
    cout << "  ДЕМОНСТРАЦИЯ РАБОТЫ ОДНОНАПРАВЛЕННОГО СПИСКА" << endl;
    cout << "==========================================" << endl << endl;
    
    LinkedList list;
    
    // 1) Добавление в начало
    cout << "--- 1) Добавление элемента в начало ---" << endl;
    list.addToFront(10);
    list.addToFront(20);
    list.addToFront(30);
    cout << endl;
    
    // 2) Добавление в конец
    cout << "--- 2) Добавление элемента в конец ---" << endl;
    list.addToBack(5);
    list.addToBack(1);
    cout << endl;
    
    // 3) Добавление по индексу
    cout << "--- 3) Добавление элемента по индексу ---" << endl;
    list.addAtIndex(15, 2);
    list.addAtIndex(25, 4);
    cout << endl;
    
    // 4) Добавление перед заданным элементом
    cout << "--- 4) Добавление элемента перед заданным ---" << endl;
    list.addBeforeValue(7, 10);
    cout << endl;
    
    // 5) Добавление после заданного элемента
    cout << "--- 5) Добавление элемента после заданного ---" << endl;
    list.addAfterValue(12, 10);
    cout << endl;
    
    cout << "Текущий список: ";
    list.print();
    cout << endl;
    
    // 6) Удаление K элементов с заданного индекса
    cout << "--- 6) Удаление K элементов с заданного индекса ---" << endl;
    list.deleteKFromIndex(1, 2);
    cout << endl;
    
    // 7) Добавление K элементов с заданного индекса
    cout << "--- 7) Добавление K элементов с заданного индекса ---" << endl;
    list.addKFromIndex(1, 3);
    cout << endl;
    
    cout << "Текущий список перед сортировкой: ";
    list.print();
    cout << endl;
    
    // 8) Сортировка методом вставки
    cout << "--- 8) Сортировка методом вставки ---" << endl;
    list.insertionSort();
    
    cout << endl << "==========================================" << endl;
    cout << "  Программа завершена." << endl;
    cout << "==========================================" << endl;
    
    return 0;
}
