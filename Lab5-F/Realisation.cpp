#include "header.h"

using namespace std;

// Отримання першої цифри числа (пріоритет)
int getPriority(int value) {
    int temp = abs(value); // працюємо з модулем числа
    while (temp >= 10) {
        temp /= 10;
    }
    return temp; // перша цифра — це пріоритет
}

// Конструктор
PriorityQueue::PriorityQueue() {
    size = 0;
}

bool PriorityQueue::isEmpty() const {
    return size == 0;
}

bool PriorityQueue::isFull() const {
    return size == MAX_SIZE;
}

// Вставка з урахуванням пріоритету:
// Найвищий пріоритет — на початок, найменший — у кінець.
void PriorityQueue::insert(int value) {
    if (isFull()) {
        cout << "Черга заповнена! Неможливо додати елемент: " << value << endl;
        return;
    }

    int newPriority = getPriority(value);

    // Шукаємо позицію для вставки
    int pos = size;
    // Пріоритети розташовані за спаданням (вищий пріоритет на початку)
    while (pos > 0 && priorities[pos - 1] < newPriority) {
        data[pos] = data[pos - 1];
        priorities[pos] = priorities[pos - 1];
        pos--;
    }

    // Вставляємо новий елемент
    data[pos] = value;
    priorities[pos] = newPriority;
    size++;

    cout << "Елемент " << value << " (пріоритет: " << newPriority << ") додано до черги." << endl;
}

// Видалення елемента з початку черги
int PriorityQueue::remove() {
    if (isEmpty()) {
        cout << "Черга порожня! Неможливо видалити елемент." << endl;
        return INT_MIN; // спеціальне значення помилки
    }

    int removedValue = data[0];

    // Зсуваємо всі елементи на одну позицію вліво
    for (int i = 0; i < size - 1; i++) {
        data[i] = data[i + 1];
        priorities[i] = priorities[i + 1];
    }
    size--;

    cout << "Видалено елемент: " << removedValue << endl;
    return removedValue;
}

// Вивід черги на екран
void PriorityQueue::display() const {
    if (isEmpty()) {
        cout << "Черга порожня." << endl;
        return;
    }

    cout << "\n==============================" << endl;
    cout << "   Поточна черга з пріоритетом" << endl;
    cout << "==============================" << endl;
    cout << setw(6) << "Індекс" << setw(12) << "Елемент" << setw(14) << "Пріоритет" << endl;
    cout << "------------------------------" << endl;
    for (int i = 0; i < size; i++) {
        cout << setw(6) << i << setw(12) << data[i] << setw(14) << priorities[i] << endl;
    }
    cout << "==============================" << endl;
}

// Поточний розмір черги
int PriorityQueue::getSize() const {
    return size;
}