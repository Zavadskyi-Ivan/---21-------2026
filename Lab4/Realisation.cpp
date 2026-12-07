#include "Library.h"
using namespace std;

// Додавання на початок
void addToStart(Book*& head, const std::string& title, const std::string& author, int year, int quantity) {
    Book* newNode = new Book;
    newNode->title = title;
    newNode->author = author;
    newNode->year = year;
    newNode->quantity = quantity;
    newNode->next = head;
    head = newNode;
}

// Додавання в кінець
void addToEnd(Book*& head, const std::string& title, const std::string& author, int year, int quantity) {
    Book* newNode = new Book;
    newNode->title = title;
    newNode->author = author;
    newNode->year = year;
    newNode->quantity = quantity;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
        return;
    }

    Book* temp = head;
    while (temp->next != nullptr) {
        temp = temp->next;
    }
    temp->next = newNode;
}

// Пошук книги за назвою (ключ)
Book* find(Book* head, const std::string& title) {
    Book* current = head;
    while (current != nullptr) {
        if (current->title == title) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// Виведення всього списку
void printList(Book* head) {
    if (head == nullptr) {
        printUTF8ln("Список порожній.");
        return;
    }

    Book* current = head;
    int count = 1;
    while (current != nullptr) {
        printUTF8(std::to_string(count++) + ". \"" + current->title + "\""
            + ", Автор: " + current->author
            + ", " + std::to_string(current->year) + " р."
            + ", Кількість: " + std::to_string(current->quantity) + " шт.\n");
        current = current->next;
    }
}

// Видалення книги за назвою
bool deleteByKey(Book*& head, const std::string& title) {
    if (head == nullptr) return false;

    // Якщо видаляємо перший елемент
    if (head->title == title) {
        Book* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    // Пошук попереднього елемента
    Book* current = head;
    while (current->next != nullptr && current->next->title != title) {
        current = current->next;
    }

    if (current->next == nullptr) return false;

    Book* toDelete = current->next;
    current->next = toDelete->next;
    delete toDelete;
    return true;
}

// Видалення всього списку
void deleteList(Book*& head) {
    Book* current = head;
    while (current != nullptr) {
        Book* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}
