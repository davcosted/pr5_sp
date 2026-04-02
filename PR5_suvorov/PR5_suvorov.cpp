// PR5_suvorov.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>

struct Node {
    Node* prev;
    Node* next;
    int data;

    ~Node() {
        std::cout << "Элемент " << data << " удален" << std::endl;
    }
};

class DoublyLinkedList {
private:
    Node* head;
    Node* tail;
    int size;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {

    }

    ~DoublyLinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
        head = nullptr;
        tail = nullptr;
        size = 0;
        std::cout << "Список очищен" << std::endl;
    }

    void push_front(int value) {
        Node* newnode = new Node();
        newnode->data = value;
        newnode->next = nullptr;
        newnode->prev = nullptr;

        if (!head) {
            head = newnode;
            tail = newnode;
        }
        else {
            newnode->next = head;
            head->prev = newnode;
            head = newnode;
        }
        size++;
    };

    void push_back(int value) {
        Node* newnode = new Node();
        newnode->data = value;
        newnode->next = nullptr;
        newnode->prev = nullptr;

        if (!head) {
            head = newnode;
            tail = newnode;
        }
        else {
            newnode->prev = tail;
            tail->next = newnode;
            tail = newnode;
        }
        size++;
    }

    void pop_front() {
        Node* newnode = head;
        head = head->next;

        if (head) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }
        delete newnode;
        size--;
    }

    void pop_back() {
        Node* newnode = tail;
        tail = tail->prev;

        if (tail) {
            tail->next = nullptr;
        }
        else {
            head = nullptr;
        }

        delete newnode;
        size--;
    }

    void sort() {
        if (size < 2) return;

        for (int i = 0; i < size - 1; i++) {
            Node* current = head;

            for (int j = 0; j < size - i - 1; j++) {
                if (current->data > current->next->data) {
                    int temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                }
                current = current->next;
            }
        }
    }

    void remove_duplicates() {
        if (size < 2) {
            return;
        }
        Node* current = head;
        while (current != nullptr) {
            Node* runner = current->next;
            while (runner != nullptr) {
                if (runner->data == current->data) {
                    Node* temp = runner;
                    runner = runner->next;
                    if (temp->prev != nullptr) {
                        temp->prev->next = temp->next;
                    }
                    if (temp->next != nullptr) {
                        temp->next->prev = temp->prev;
                    }
                    if (temp == head)
                    {
                        head = temp->next;
                    }
                    if (temp == tail)
                    {
                        tail = temp->prev;
                    }

                    delete temp;
                    size--;
                }
                else {
                    runner = runner->next;
                }
            }
            current = current->next;
        }
    }

    void Print_forward() {
        if (head == nullptr) return;
        Node* current = head;
        while (current != nullptr) {
            std::cout << current->data << " ";
            current = current->next;
        }
    }

    bool Search(int value) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == value) {
                std::cout << "Элемент содержится в списке" << std::endl;
                return true;
            }
            current = current->next;
        }
        std::cout << "Элемент отсутствует" << std::endl;
        return false;
    }

    void Print_Back() {
        Node* current = tail;
        while (current != nullptr) {
            std::cout << current->data << " ";
            current = current->prev;
        }
        std::cout << std::endl;
    }

};


int main() {
    setlocale(LC_ALL, "RU");
    DoublyLinkedList* list = new DoublyLinkedList();
    int choice;
    int value;

    do {
        std::cout << std::endl;
        std::cout << "1. Добавить элемент в начало" << std::endl;
        std::cout << "2. Добавить элемент в конец" << std::endl;
        std::cout << "3. Удалить из начала" << std::endl;
        std::cout << "4. Удалить из конца" << std::endl;
        std::cout << "5. Вывести список с начала" << std::endl;
        std::cout << "6. Вывести список с конца" << std::endl;
        std::cout << "7. Поиск элемента" << std::endl;
        std::cout << "8. Сортировка" << std::endl;
        std::cout << "9. Удалить дубликаты" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Выберите действие: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            system("cls");
            std::cout << "Введите значение: ";
            std::cin >> value;
            list->push_front(value);
            std::cout << "Элемент добавлен в начало" << std::endl;
            break;

        case 2:
            system("cls");
            std::cout << "Введите значение: ";
            std::cin >> value;
            list->push_back(value);
            std::cout << "Элемент добавлен в конец" << std::endl;
            break;

        case 3:
            system("cls");
            list->pop_front();
            break;

        case 4:
            system("cls");
            list->pop_back();
            break;

        case 5:
            system("cls");
            std::cout << "Список с начала: ";
            list->Print_forward();
            break;

        case 6:
            system("cls");
            std::cout << "Список с конца: ";
            list->Print_Back();
            break;

        case 7:
            system("cls");
            std::cout << "Введите значение для поиска: ";
            std::cin >> value;
            list->Search(value);
            break;

        case 8:
            system("cls");
            list->sort();
            break;

        case 9:
            system("cls");
            list->remove_duplicates();
            break;

        case 0:
            std::cout << "Выход из программы" << std::endl;
            break;

        default:
            std::cout << "Неверный выбор" << std::endl;
            break;
        }

    } while (choice != 0);
    delete list;
    return 0;
}