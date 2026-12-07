#include "tree_books.h"
#include <iostream>
#include <limits>
#include <clocale>
#include <list>
#include <cstring>
#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

BookNode* createBookNode(Book book) {
    BookNode* newNode = new BookNode;
    newNode->data = book;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

// Повернути список книг за замовчуванням
std::list<Book> loadDefaultBooks() {
    std::list<Book> l;
    l.push_back({1, "Кобзар", "Тарас Шевченко", 1840});
    l.push_back({2, "Лісова пісня", "Леся Українка", 1911});
    l.push_back({3, "Енеїда", "Іван Котляревський", 1798});
    return l;
}

BookNode* insertBook(BookNode* root, Book book) {
    if (root == nullptr) return createBookNode(book);
    if (book.id < root->data.id) {
        root->left = insertBook(root->left, book);
    }
    else {
        root->right = insertBook(root->right, book);
    }
    return root;
}

// Простий in-order друк
void printBooksInOrder(BookNode* root) {
    if (root == nullptr) return;
    printBooksInOrder(root->left);
    std::cout << "ID: " << root->data.id
              << " | \"" << root->data.title << "\" | Автор: " << root->data.author
              << " | Рік: " << root->data.year << "\n";
    printBooksInOrder(root->right);
}

void printBooksInOrder(BookNode* root, BookArray& result) {
    if (root == nullptr) return;
    printBooksInOrder(root->left, result);

    // виводимо запис
    std::cout << "ID: " << root->data.id
              << " | \"" << root->data.title << "\" | Автор: " << root->data.author
              << " | Рік: " << root->data.year << "\n";

    // Додаємо запис в BookArray (захист від переповнення)
    const int capacity = static_cast<int>(sizeof(result.arr) / sizeof(result.arr[0]));
    if (result.cnt < capacity) {
        result.arr[result.cnt] = root->data;
        result.cnt++;
    }

    printBooksInOrder(root->right, result);
}

// Зберегти книги в масив
static void saveBooksRec(BookNode* root, BookArray& out) {
    if (!root) return;
    saveBooksRec(root->left, out);
    const int capacity = static_cast<int>(sizeof(out.arr) / sizeof(out.arr[0]));
    if (out.cnt < capacity) {
        out.arr[out.cnt++] = root->data;
    }
    saveBooksRec(root->right, out);
}

void saveBooksToArray(BookNode* root, BookArray& out) {
    out.cnt = 0;
    saveBooksRec(root, out);
}

BookNode* findBookById(BookNode* root, int targetId) {
    if (root == nullptr || root->data.id == targetId) {
        return root;
    }
    if (targetId < root->data.id) {
        return findBookById(root->left, targetId);
    }
    return findBookById(root->right, targetId);
}

void freeBookTree(BookNode* root) {
    if (root == nullptr) return;
    freeBookTree(root->left);
    freeBookTree(root->right);
    delete root;
}

// Реалізація безпечного введення структури Book
Book inputBook() {
    Book b;
    std::cout << "Введіть унікальний ID книги (ціле число): ";
    std::cin >> b.id;

    // Очищаємо буфер після введення числа, щоб getline не зчитав пустий рядок
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Введіть назву книги: ";
    std::getline(std::cin, b.title);

    std::cout << "Введіть автора книги: ";
    std::getline(std::cin, b.author);

    std::cout << "Введіть рік видання: ";
    std::cin >> b.year;

    return b;
}
