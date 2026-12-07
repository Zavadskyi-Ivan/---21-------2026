// book.cpp
// Файл з реалізацією функцій для роботи зі структурою Book

#include "book.h"    // Підключення заголовного файлу
#include <iostream>  // Підключення для введення/виведення
#include <string>    // Підключення для роботи з рядками

using namespace std; // Використання стандартного простору імен

// Реалізація функції для виведення масиву структур на екран
void printBooks(Book arr[], int n) {
    cout << "---------------------------------------------------------" << endl;
    cout << "| Назва книги | Автор | Рік | Кількість |" << endl;
    cout << "---------------------------------------------------------" << endl;

    for (int i = 0; i < n; i++) { // Цикл проходу по всіх елементах масиву
        cout << "| " << arr[i].title; // Виведення назви

        // Форматування для рівного відображення (додаємо пробіли)
        cout << string(13 - arr[i].title.length(), ' ') << " | ";
        cout << arr[i].author;
        cout << string(8 - arr[i].author.length(), ' ') << " | ";
        cout << arr[i].year << " | ";
        cout << arr[i].quantity;
        cout << string(10 - to_string(arr[i].quantity).length(), ' ') << " |" << endl;
    }
    cout << "---------------------------------------------------------" << endl;
}

// ---- Реалізація функцій для сортування за РОКОМ ВИХОДУ (за зростанням) ----

// Функція порівняння для сортування за роком виходу (за зростанням)
// Повертає true, якщо рік першої книги (a) більший за рік другої (b)
// Це потрібно для побудови max-heap, де в корені буде більший рік
bool compareByYear(const Book& a, const Book& b) {
    return a.year > b.year; // для heap sort: більший рік має бути в корені
}

// Функція для "просіювання" елемента вниз (heapify) для сортування за роком
// n - розмір купи, i - індекс кореня піддерева, яке потрібно перебудувати
void heapifyByYear(Book arr[], int n, int i) {
    int largest = i;       // Припускаємо, що корінь - найбільший елемент
    int left = 2 * i + 1;  // Лівий нащадок (індекс у масиві)
    int right = 2 * i + 2; // Правий нащадок

    // Якщо лівий нащадок існує і його рік більший за рік поточного "найбільшого"
    if (left < n && compareByYear(arr[left], arr[largest])) {
        largest = left;
    }

    // Якщо правий нащадок існує і його рік більший за рік поточного "найбільшого"
    if (right < n && compareByYear(arr[right], arr[largest])) {
        largest = right;
    }

    // Якщо найбільший елемент не корінь, міняємо місцями
    if (largest != i) {
        swap(arr[i], arr[largest]); // Обмін елементів

        // Рекурсивно викликаємо heapify для піддерева, яке могло бути порушене
        heapifyByYear(arr, n, largest);
    }
}

// Головна функція пірамідального сортування за роком виходу (за зростанням)
void heapSortByYear(Book arr[], int n) {
    // Побудова купи (heapify) для всіх непослідовних вузлів
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyByYear(arr, n, i);
    }

    // Один за одним витягуємо елементи з купи
    for (int i = n - 1; i > 0; i--) {
        // Переміщуємо поточний корінь у кінець масиву
        swap(arr[0], arr[i]);
        // Викликаємо heapify для зменшеної купи
        heapifyByYear(arr, i, 0);
    }
}

// ---- Реалізація функцій для сортування за КІЛЬКІСТЮ У БІБЛІОТЕЦІ (за спаданням) ----

// Функція порівняння для сортування за кількістю (за спаданням)
// Повертає true, якщо кількість першої книги (a) більша за кількість другої (b)
// Це потрібно для побудови max-heap, де в корені буде максимальна кількість
bool compareByQuantity(const Book& a, const Book& b) {
    return a.quantity > b.quantity;
}

// Функція heapify для сортування за кількістю
void heapifyByQuantity(Book arr[], int n, int i) {
    int largest = i;       // Припускаємо, що корінь - найбільший елемент
    int left = 2 * i + 1;  // Лівий нащадок
    int right = 2 * i + 2; // Правий нащадок

    // Порівнюємо за кількістю (більша кількість - більший елемент)
    if (left < n && compareByQuantity(arr[left], arr[largest])) {
        largest = left;
    }

    if (right < n && compareByQuantity(arr[right], arr[largest])) {
        largest = right;
    }

    // Якщо найбільший елемент не корінь, міняємо місцями
    if (largest != i) {
        swap(arr[i], arr[largest]); // Обмін елементів

        // Рекурсивно викликаємо heapify для піддерева
        heapifyByQuantity(arr, n, largest);
    }
}

// Головна функція пірамідального сортування за кількістю (за спаданням)
void heapSortByQuantity(Book arr[], int n) {
    // Побудова купи (heapify) для всіх непослідовних вузлів
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapifyByQuantity(arr, n, i);
    }

    // Один за одним витягуємо елементи з купи
    for (int i = n - 1; i > 0; i--) {
        // Переміщуємо поточний корінь у кінець масиву
        swap(arr[0], arr[i]);
        // Викликаємо heapify для зменшеної купи
        heapifyByQuantity(arr, i, 0);
    }
}