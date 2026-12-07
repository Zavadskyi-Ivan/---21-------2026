#include "Book.h"
#include <algorithm>
#include <map>
#include <iostream>

using namespace std;

void printBook(const Book& b) {
    cout << "Шифр: " << b.code
        << " | Назва: " << b.title
        << " | Автор: " << b.author
        << " | Рік: " << b.year
        << " | Кількість: " << b.quantity << endl;
}

void printAllBooks(const Book books[], int count) {
    if (count == 0) {
        cout << "Список книг порожній." << endl;
        return;
    }
    for (int i = 0; i < count; i++) {
        printBook(books[i]);
    }
}

void countBooksPerYear(const Book books[], int count) {
    if (count == 0) {
        cout << "Немає даних для підрахунку." << endl;
        return;
    }

    map<int, int> yearCount;
    for (int i = 0; i < count; i++) {
        yearCount[books[i].year]++;
    }

    cout << "\nКількість книг за роками випуску:" << endl;
    for (const auto& p : yearCount) {
        cout << "Рік " << p.first << ": " << p.second << " книг(и)" << endl;
    }
}

void printYearRating(const Book books[], int count) {
    if (count == 0) {
        cout << "Немає даних для побудови рейтингу." << endl;
        return;
    }

    map<int, int> yearCount;
    for (int i = 0; i < count; i++) {
        yearCount[books[i].year]++;
    }

    // Створюємо масив пар (рік, кількість)
    pair<int, int> rating[100];
    int ratingSize = 0;
    for (const auto& p : yearCount) {
        rating[ratingSize++] = p;
    }

    // Сортуємо бульбашкою 
    for (int i = 0; i < ratingSize - 1; i++) {
        for (int j = 0; j < ratingSize - i - 1; j++) {
            if (rating[j].second < rating[j + 1].second) {
                swap(rating[j], rating[j + 1]);
            }
        }
    }

    cout << "\nРейтинг років випуску за кількістю книг:" << endl;
    for (int i = 0; i < ratingSize; i++) {
        cout << i + 1 << ". Рік " << rating[i].first << " — " << rating[i].second << " книг" << endl;
    }
}

void sortBooksByYear(Book books[], int count) {
    // Сортування бульбашкою за роком
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (books[j].year > books[j + 1].year) {
                swap(books[j], books[j + 1]);
            }
        }
    }
    cout << "Книги відсортовано за роком видання (за зростанням)." << endl;
}

int binarySearchByYear(const Book books[], int count, int targetYear) {
    int left = 0, right = count - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (books[mid].year == targetYear) {
            // Знаходимо перший елемент з таким роком
            while (mid > 0 && books[mid - 1].year == targetYear) {
                mid--;
            }
            return mid;
        }
        else if (books[mid].year < targetYear) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }
    return -1;
}

void searchAndPrintByYear(Book books[], int count, int targetYear) {
    if (count == 0) {
        cout << "Список книг порожній." << endl;
        return;
    }

    sortBooksByYear(books, count);

    int index = binarySearchByYear(books, count, targetYear);
    if (index == -1) {
        cout << "Книг з роком " << targetYear << " не знайдено." << endl;
        return;
    }
    cout << "Знайдені книги з роком " << targetYear << ":" << endl;
    for (int i = index; i < count && books[i].year == targetYear; i++) {
        printBook(books[i]);
    }
}