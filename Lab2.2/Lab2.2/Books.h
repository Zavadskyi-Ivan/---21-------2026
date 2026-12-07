// book.h
// Заголовний файл з оголошенням структури Book та прототипів функцій

#ifndef BOOK_H  // Захист від повторного включення
#define BOOK_H

#include <string>  // Підключення для роботи з рядками

using namespace std;  // Використання стандартного простору імен

// Оголошення структури Book, яка описує книгу
struct Book {
    string title;   // Назва книги
    string author;  // Автор книги
    int year;       // Рік виходу
    int quantity;   // Кількість у бібліотеці
};

// Прототипи функцій (оголошення без реалізації)

// Функція для виведення масиву структур на екран
void printBooks(Book arr[], int n);

// Функції для сортування за роком виходу (за зростанням)
bool compareByYear(const Book& a, const Book& b);
void heapifyByYear(Book arr[], int n, int i);
void heapSortByYear(Book arr[], int n);

// Функції для сортування за кількістю у бібліотеці (за спаданням)
bool compareByQuantity(const Book& a, const Book& b);
void heapifyByQuantity(Book arr[], int n, int i);
void heapSortByQuantity(Book arr[], int n);

#endif  // Кінець захисту від повторного включення#pragma once
