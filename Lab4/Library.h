#pragma once
#include <iostream>
#include <string>

struct Book {
    std::string title;
    std::string author;
    int year;
    int quantity;
    Book* next;
};

void addToStart(Book*& head, const std::string& title, const std::string& author, int year, int quantity);
void addToEnd(Book*& head, const std::string& title, const std::string& author, int year, int quantity);
Book* find(Book* head, const std::string& title);
void printList(Book* head);
bool deleteByKey(Book*& head, const std::string& title);
void deleteList(Book*& head);
void printUTF8(const std::string& s);
void printUTF8ln(const std::string& s);
