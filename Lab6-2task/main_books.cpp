#include <iostream>
#include <clocale>
#include <cstdlib>
#include <limits>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <io.h>
#include <fcntl.h>
#include <windows.h>
#endif
#include "tree_books.h"

int main() {
#if defined(_WIN32)
    setlocale(LC_ALL, "uk_UA.UTF-8");
    system("chcp 65001 > nul");
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#else
    setlocale(LC_ALL, "");
#endif

    BookNode* bookTree = nullptr;
    // Заповнимо дерево книгами за замовчуванням, щоб воно не було порожнім
    {
        auto defaults = loadDefaultBooks();
        for (const auto& b : defaults) {
            bookTree = insertBook(bookTree, b);
        }
    }

    while (true) {
        std::cout << "=== Завдання 2: Прикладне дерево книг ===\n";
        std::cout << "1) Додати книги\n";
        std::cout << "2) Показати всі книги\n";
        std::cout << "3) Знайти книгу за ID\n";
        std::cout << "4) Видалити дерево і вийти\n";
        std::cout << "Виберіть опцію: ";

        int cmd;
        if (!(std::cin >> cmd)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Невірний ввід. Спробуйте ще раз.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (cmd == 1) {
            int count;
            std::cout << "Скільки книг ви хочете додати до дерева? ";
            if (!(std::cin >> count) || count <= 0) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Невірний ввід кількості.\n";
                continue;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            for (int i = 0; i < count; ++i) {
                std::cout << "\n--- Введення книги №" << i + 1 << " ---\n";
                Book newBook = inputBook();
                bookTree = insertBook(bookTree, newBook);
            }
            std::cout << "\nКниги додано.\n";
        }
        else if (cmd == 2) {
            std::cout << "\n--- Список книг (автоматично відсортований деревом за ID) ---\n";
            if (bookTree == nullptr) {
                std::cout << "Дерево порожнє.\n";
            }
            else {
                printBooksInOrder(bookTree);
            }
        }
        else if (cmd == 3) {
            if (bookTree == nullptr) {
                std::cout << "Дерево порожнє. Додайте книги спочатку.\n";
                continue;
            }
            int searchId;
            std::cout << "Введіть ID книги, яку потрібно знайти: ";
            if (!(std::cin >> searchId)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Невірний ввід ID.\n";
                continue;
            }
            BookNode* found = findBookById(bookTree, searchId);
            if (found != nullptr) {
                std::cout << "Знайдено книгу: \"" << found->data.title << "\" | Автор: " << found->data.author << " | Рік: " << found->data.year << "\n";
            }
            else {
                std::cout << "Книгу з ID " << searchId << " не знайдено.\n";
            }
        }
        else if (cmd == 4) {
            freeBookTree(bookTree);
            bookTree = nullptr;
            std::cout << "Дерево видалено. Вихід.\n";
            break;
        }
        else {
            std::cout << "Невідома опція. Спробуйте ще раз.\n";
        }
    }

    return 0;
}
