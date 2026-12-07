#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include <iomanip>
#include <climits>

const int MAX_SIZE = 100;

int getPriority(int value);

class PriorityQueue {
private:
    int data[MAX_SIZE];        // масив для зберігання елементів
    int priorities[MAX_SIZE];  // масив пріоритетів
    int front;                 // індекс першого елемента
    int rear;                  // індекс останнього елемента
    int count;                 // поточна кількість елементів

public:
    PriorityQueue();

    bool isEmpty() const;
    bool isFull() const;
    void insert(int value);
    int remove();
    void display() const;
    int getSize() const;
};

#endif