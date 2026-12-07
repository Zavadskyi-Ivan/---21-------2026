// Ensure the header is included only once
#pragma once

#include <iostream>
#include <string>

const int MAX_BOOKS = 100;  // максимальна кількість книг

struct Book {
    std::string code;
    std::string title;
    std::string author;
    int year;
    int quantity;
};

// Функції
void printBook(const Book& b);
void printAllBooks(const Book books[], int count);
void countBooksPerYear(const Book books[], int count);
void printYearRating(const Book books[], int count);
void sortBooksByYear(Book books[], int count);
int binarySearchByYear(const Book books[], int count, int targetYear);
void searchAndPrintByYear(Book books[], int count, int targetYear);
