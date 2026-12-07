#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <iomanip>
#include <climits>

using namespace std;

const int MAX_SIZE = 100; // максимальний розмір черги

// Функція для отримання пріоритету (перша цифра числа)
int getPriority(int value);

// Клас "Черга з пріоритетом"
class PriorityQueue {
private:
    int data[MAX_SIZE];         // масив для зберігання елементів
    int priorities[MAX_SIZE];   // масив пріоритетів
    int size;                   // поточна кількість елементів

public:
    PriorityQueue();            // конструктор

    bool isEmpty() const;       // перевірка на порожнечу
    bool isFull() const;        // перевірка на заповненість
    void insert(int value);     // вставка елемента згідно пріоритету
    int remove();               // видалення елемента з початку черги
    void display() const;       // вивід черги на екран
    int getSize() const;        // поточний розмір
};

#endif#pragma once
