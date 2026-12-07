#include "Library.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <clocale>
#include <string>
#include <limits>
using namespace std;

void printUTF8(const std::string& s) {
    if (s.empty()) return;
    int wideLen = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), NULL, 0);
    if (wideLen <= 0) return;
    std::wstring w; w.resize(wideLen);
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], wideLen);
    DWORD written = 0;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    WriteConsoleW(h, w.c_str(), (DWORD)w.size(), &written, NULL);
}

void printUTF8ln(const std::string& s) {
    printUTF8(s);
    printUTF8("\n");
}

// Simple test runner integrated into Main.cpp (no separate Tests.cpp file)
void run_tests() {
    int passed = 0;
    int failed = 0;

    auto pass = [&](const std::string &name){ printUTF8ln(std::string("[PASS] ") + name); ++passed; };
    auto fail = [&](const std::string &name, const std::string &msg){ printUTF8ln(std::string("[FAIL] ") + name + std::string(": ") + msg); ++failed; };

    // Test 1: basic add / find
    {
        Book* head = nullptr;
        addToStart(head, "C++ Primer", "Lippman", 2012, 3);
        if (find(head, "C++ Primer") != nullptr) pass("basic_add_find");
        else fail("basic_add_find", "added book was not found");
        deleteList(head);
    }

    // Test 2: delete works
    {
        Book* head = nullptr;
        addToStart(head, "TestBook", "Author", 2000, 1);
        if (deleteByKey(head, "TestBook")) pass("basic_delete");
        else fail("basic_delete", "deleteByKey returned false");
        deleteList(head);
    }

    // Test 3: validation for empty title (expected behavior: reject empty title)
    // Current implementation DOES accept empty title; this test will therefore FAIL and demonstrate the weakness.
    {
        Book* head = nullptr;
        addToStart(head, "", "NoName", 2000, 1);
        if (find(head, "") == nullptr) pass("validation_empty_title");
        else fail("validation_empty_title", "empty title was accepted (no validation present)");
        deleteList(head);
    }

    // Test 4: case-insensitive search (expected behavior: find should be case-insensitive)
    // Current implementation is case-sensitive; this test will FAIL.
    {
        Book* head = nullptr;
        addToStart(head, "C++ Primer", "Lippman", 2012, 3);
        if (find(head, "c++ primer") != nullptr) pass("case_insensitive_search");
        else fail("case_insensitive_search", "search is case-sensitive (no normalization)");
        deleteList(head);
    }

    // Test 5: deleting duplicates (expected behavior: deleteByKey removes all matches)
    // Current implementation removes only the first match; this test will FAIL.
    {
        Book* head = nullptr;
        addToStart(head, "DupBook", "A", 1999, 1);
        addToEnd(head, "DupBook", "B", 2000, 2);
        deleteByKey(head, "DupBook");
        if (find(head, "DupBook") == nullptr) pass("delete_duplicates");
        else fail("delete_duplicates", "duplicates remain after single deleteByKey call");
        deleteList(head);
    }

    printUTF8ln(std::string("\nTest summary: passed = ") + std::to_string(passed) + ", failed = " + std::to_string(failed));
}

int main(int argc, char** argv) {
    Book* head = nullptr;
    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--test" || arg == "-t") {
            run_tests();
            return 0;
        }
    }
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    ios::sync_with_stdio(false);
#endif
    setlocale(LC_ALL, "");
    int choice;
    std::string title, author;
    int year, quantity;

    while (true) {
        printUTF8ln("\n========================================");
        printUTF8ln("   БІБЛІОТЕКА - РОБОТА ЗІ СПИСКОМ КНИГ");
        printUTF8ln("========================================");
        printUTF8ln("1. Додати книгу на початок списку");
        printUTF8ln("2. Додати книгу в кінець списку");
        printUTF8ln("3. Пошук книги за назвою");
        printUTF8ln("4. Вивести весь список");
        printUTF8ln("5. Видалити книгу за назвою");
        printUTF8ln("6. Видалити весь список");
        printUTF8ln("0. Вихід");
        printUTF8ln("----------------------------------------");
        printUTF8("Ваш вибір: ");
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "❌ Невірний ввід. Спробуйте ще раз." << endl;
            continue;
        }
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // очистити залишок рядка

        switch (choice) {
        case 1:
            printUTF8("Назва книги: ");
            std::getline(cin, title);
            printUTF8("Автор: ");
            std::getline(cin, author);
            printUTF8("Рік виходу: ");
            cin >> year;
            printUTF8("Кількість у бібліотеці: ");
            cin >> quantity;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            addToStart(head, title, author, year, quantity);
            printUTF8ln("✓ Книгу додано на початок списку.");
            break;

        case 2:
            printUTF8("Назва книги: ");
            std::getline(cin, title);
            printUTF8("Автор: ");
            std::getline(cin, author);
            printUTF8("Рік виходу: ");
            cin >> year;
            printUTF8("Кількість у бібліотеці: ");
            cin >> quantity;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            addToEnd(head, title, author, year, quantity);
            printUTF8ln("✓ Книгу додано в кінець списку.");
            break;

        case 3: {
            printUTF8("Назва книги для пошуку: ");
            std::getline(cin, title);
            Book* found = find(head, title);
            if (found != nullptr) {
                printUTF8ln("\n*** КНИГУ ЗНАЙДЕНО ***");
                printUTF8ln(std::string("Назва: ") + found->title);
                printUTF8ln(std::string("Автор: ") + found->author);
                printUTF8ln(std::string("Рік виходу: ") + std::to_string(found->year));
                printUTF8ln(std::string("Кількість у бібліотеці: ") + std::to_string(found->quantity) + " шт.");
            }
            else {
                printUTF8ln(std::string("❌ Книгу \"") + title + "\" не знайдено.");
            }
            break;
        }

        case 4:
            printUTF8ln("\n=== СПИСОК КНИГ У БІБЛІОТЕЦІ ===");
            printList(head);
            break;

        case 5:
            printUTF8("Назва книги для видалення: ");
            std::getline(cin, title);
            if (deleteByKey(head, title)) {
                printUTF8ln(std::string("✓ Книгу \"") + title + "\" видалено.");
            }
            else {
                printUTF8ln(std::string("❌ Книгу \"") + title + "\" не знайдено.");
            }
            break;

        case 6:
            deleteList(head);
            printUTF8ln("✓ Весь список книг видалено.");
            break;

        case 0:
            deleteList(head);
            printUTF8ln("До побачення!");
            return 0;

        default:
            printUTF8ln("❌ Невірний вибір. Спробуйте ще раз.");
        }
    }

    return 0;
}
