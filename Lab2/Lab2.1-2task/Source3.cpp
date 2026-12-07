#include <iostream>
#include <cstring>  // для strcpy (або strcpy_s)
#include <algorithm> // для sort (C++11)
using namespace std;

// Максимальна кількість книг у масиві
#define MAX_BOOKS 100

// Структура "Книга"
struct Book {
    char title[100];      // назва книги
    char author[100];     // автор
    int year;             // рік виходу
    int quantity;         // кількість у бібліотеці
};

// Допоміжна структура для підрахунку книг за роками
struct YearCount {
    int year;        // рік
    int count;       // кількість книг цього року
};

// Функція для підрахунку кількості книг за роками
int countBooksByYear(const Book books[], int bookCount, YearCount years[], int& yearCount) {
    yearCount = 0;
    for (int i = 0; i < bookCount; i++) {
        int currentYear = books[i].year;
        bool found = false;

        // Перевіряємо, чи вже є такий рік у масиві years
        for (int j = 0; j < yearCount; j++) {
            if (years[j].year == currentYear) {
                years[j].count += books[i].quantity; // додаємо кількість книг
                found = true;
                break;
            }
        }

        // Якщо рік новий — додаємо
        if (!found) {
            years[yearCount].year = currentYear;
            years[yearCount].count = books[i].quantity;
            yearCount++;
        }
    }
    return yearCount;
}

// Функція для сортування років за кількістю книг (за спаданням)
void sortYearsByCount(YearCount years[], int yearCount) {
    // Просте сортування бульбашкою
    for (int i = 0; i < yearCount - 1; i++) {
        for (int j = 0; j < yearCount - i - 1; j++) {
            if (years[j].count < years[j + 1].count) {
                // Міняємо місцями
                YearCount temp = years[j];
                years[j] = years[j + 1];
                years[j + 1] = temp;
            }
        }
    }
}

// Функція для виведення рейтингу років
void printYearRating(const YearCount years[], int yearCount) {
    cout << "\n=== Рейтинг років випуску за кількістю книг ===\n";
    cout << "Рік\tКількість книг\n";
    cout << "----------------------\n";
    for (int i = 0; i < yearCount; i++) {
        cout << years[i].year << "\t" << years[i].count << "\n";
    }
}

// Функція для виведення всіх книг
void printAllBooks(const Book books[], int bookCount) {
    cout << "\n=== Список книг ===\n";
    for (int i = 0; i < bookCount; i++) {
        cout << "Книга " << i + 1 << ":\n";
        cout << "  Назва: " << books[i].title << "\n";
        cout << "  Автор: " << books[i].author << "\n";
        cout << "  Рік: " << books[i].year << "\n";
        cout << "  Кількість: " << books[i].quantity << "\n\n";
    }
}

int main() {
    // Ініціалізація масиву книг
    Book books[MAX_BOOKS];
    int bookCount = 0;

    // Додаємо тестові дані
    // Можна також реалізувати введення з клавіатури або з файлу

    // Книга 1
    strcpy_s(books[bookCount].title, "Майстер і Маргарита");
    strcpy_s(books[bookCount].author, "Булгаков М.О.");
    books[bookCount].year = 1967;
    books[bookCount].quantity = 5;
    bookCount++;

    // Книга 2
    strcpy_s(books[bookCount].title, "Собаче серце");
    strcpy_s(books[bookCount].author, "Булгаков М.О.");
    books[bookCount].year = 1925;
    books[bookCount].quantity = 3;
    bookCount++;

    // Книга 3
    strcpy_s(books[bookCount].title, "Кобзар");
    strcpy_s(books[bookCount].author, "Шевченко Т.Г.");
    books[bookCount].year = 1840;
    books[bookCount].quantity = 10;
    bookCount++;

    // Книга 4
    strcpy_s(books[bookCount].title, "Захар Беркут");
    strcpy_s(books[bookCount].author, "Франко І.Я.");
    books[bookCount].year = 1883;
    books[bookCount].quantity = 4;
    bookCount++;

    // Книга 5 (ще одна книга 1967 року)
    strcpy_s(books[bookCount].title, "Червоне і чорне");
    strcpy_s(books[bookCount].author, "Стендаль");
    books[bookCount].year = 1967;
    books[bookCount].quantity = 2;
    bookCount++;
    // Книга 6
    strcpy_s(books[bookCount].title, "Тіні забутих предків");
    strcpy_s(books[bookCount].author, "Коцюбинський М.М.");
    books[bookCount].year = 1911;
    books[bookCount].quantity = 7;
    bookCount++;

    // Виводимо всі книги
    printAllBooks(books, bookCount);

    // Підраховуємо кількість книг за роками
    YearCount years[MAX_BOOKS]; // максимум стільки ж, скільки книг
    int yearCount = 0;
    countBooksByYear(books, bookCount, years, yearCount);

    // Виводимо проміжний результат (до сортування)
    cout << "\n=== Кількість книг за роками (не сортовано) ===\n";
    for (int i = 0; i < yearCount; i++) {
        cout << years[i].year << ": " << years[i].count << " шт.\n";
    }

    // Сортуємо за кількістю книг
    sortYearsByCount(years, yearCount);

    // Виводимо рейтинг
    printYearRating(years, yearCount);

    return 0;
}