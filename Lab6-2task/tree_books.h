#ifndef TREE_BOOKS_H
#define TREE_BOOKS_H

#include <string>
#include <list>

struct Book {
    int id;
    std::string title;
    std::string author;
    int year;
};

struct BookNode {
    Book data;
    BookNode* left;
    BookNode* right;
};

struct BookArray {
    Book arr[100];
    int cnt = 0;
};

// Прототипи функцій
BookNode* createBookNode(Book book);
BookNode* insertBook(BookNode* root, Book book);
void printBooksInOrder(BookNode* root);
// Перевантаження: друк та збереження в BookArray
void printBooksInOrder(BookNode* root, BookArray& result);
// Зберегти книги з дерева в масив (in-order)
void saveBooksToArray(BookNode* root, BookArray& out);
BookNode* findBookById(BookNode* root, int targetId);
void freeBookTree(BookNode* root);

// Нова функція для введення даних про книгу з клавіатури
Book inputBook();

// Зібрати книги з дерева у список (in-order)
std::list<Book> collectBooks(BookNode* root);
// Набір книг за замовчуванням для початкового заповнення
std::list<Book> loadDefaultBooks();

// Зберегти книги з дерева в масив (in-order)
void saveBooksToArray(BookNode* root, BookArray& out);

#endif