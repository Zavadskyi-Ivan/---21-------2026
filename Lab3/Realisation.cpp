#include "Book.h"
#include <windows.h>
#include <iostream>

using namespace std;

int main() {
    // Установить кодовую страницу консоли в UTF-8 для корректного вывода кириллицы
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    Book library[MAX_BOOKS] = {
        {"001", "Сто років самотності", "Габрієль Гарсія Маркес", 1967, 5},
        {"002", "1984", "Джордж Орвелл", 1949, 3},
        {"003", "Майстер і Маргарита", "Михайло Булгаков", 1967, 4},
        {"004", "Злочин і кара", "Федір Достоєвський", 1866, 2},
        {"005", "Ловець у житі", "Джером Д. Селінджер", 1951, 1},
        {"006", "Гордість і упередження", "Джейн Остін", 1813, 2},
        {"007", "Великий Гетсбі", "Френсіс Скотт Фіцджеральд", 1925, 3},
        {"008", "Убити пересмішника", "Харпер Лі", 1960, 4},
        {"009", "Незнайомець", "Альбер Камю", 1942, 1},
        {"010", "Три товариші", "Еріх Марія Ремарк", 1938, 2}
    };
    int bookCount = 10;  // кількість реально заповнених елементів

    int choice;
    do {
        cout << "\n================= МЕНЮ =================" << endl;
        cout << "1. Вивести всі книги" << endl;
        cout << "2. Підрахувати кількість книг кожного року" << endl;
        cout << "3. Побудувати рейтинг років" << endl;
        cout << "4. Відсортувати книги за роком" << endl;
        cout << "5. Пошук книги за роком (дихотомія)" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            printAllBooks(library, bookCount);
            break;
        case 2:
            countBooksPerYear(library, bookCount);
            break;
        case 3:
            printYearRating(library, bookCount);
            break;
        case 4:
            sortBooksByYear(library, bookCount);
            break;
        case 5: {
            int year;
            cout << "Введіть рік для пошуку: ";
            cin >> year;
            searchAndPrintByYear(library, bookCount, year);
            break;
        }
        case 0:
            cout << "Програма завершена." << endl;
            break;
        default:
            cout << "Некоректний вибір." << endl;
        }
    } while (choice != 0);

    return 0;
}