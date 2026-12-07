#include "header.h"

using namespace std;

// Отримання пріоритету (перша цифра числа)
int getPriority(int value) {
    int temp = abs(value);
    while (temp >= 10) {
        temp /= 10;
    }
    return temp;
}

// Конструктор
PriorityQueue::PriorityQueue() {
    front = -1;   // -1 означає "порожня черга"
    rear = -1;
    count = 0;
}

// Перевірка на порожнечу
bool PriorityQueue::isEmpty() const {
    return count == 0;
}

// Перевірка на заповненість
bool PriorityQueue::isFull() const {
    return count == MAX_SIZE;
}

/*
 * Вставка елемента з урахуванням пріоритету.
 * Використовуємо циклічний масив — без зсуву!
 * Елементи з вищим пріоритетом вставляються ближче до front.
 */
void PriorityQueue::insert(int value) {
    if (isFull()) {
        cout << "Черга заповнена! Неможливо додати елемент: " << value << endl;
        return;
    }

    int newPriority = getPriority(value);

    // Випадок 1: Черга порожня — просто вставляємо
    if (isEmpty()) {
        front = 0;
        rear = 0;
        data[rear] = value;
        priorities[rear] = newPriority;
        count++;
        cout << "Елемент " << value << " (пріоритет: " << newPriority << ") додано до черги." << endl;
        return;
    }

    // Випадок 2: Черга не порожня — шукаємо місце для вставки
    // без фізичного зсуву, а логічно переставляючи front/rear

    // Якщо новий пріоритет вищий за пріоритет front — 
    // вставляємо перед front (новий front)
    if (newPriority >= priorities[front]) {
        // Рухаємо front на одну позицію назад (циклічно)
        front = (front - 1 + MAX_SIZE) % MAX_SIZE;
        data[front] = value;
        priorities[front] = newPriority;
        count++;
        cout << "Елемент " << value << " (пріоритет: " << newPriority << ") додано на початок черги." << endl;
        return;
    }

    // Якщо новий пріоритет нижчий за пріоритет rear —
    // вставляємо після rear (новий rear)
    if (newPriority <= priorities[rear]) {
        rear = (rear + 1) % MAX_SIZE;
        data[rear] = value;
        priorities[rear] = newPriority;
        count++;
        cout << "Елемент " << value << " (пріоритет: " << newPriority << ") додано в кінець черги." << endl;
        return;
    }

    // Випадок 3: Пріоритет десь посередині.
    // Тут без зсуву не обійтися, але це трапляється рідше.
    // Зсуваємо ТІЛЬКИ елементи з меншим пріоритетом, ніж новий.

    // Знаходимо позицію для вставки (логічний індекс від front)
    int logicalPos = 1; // 0 — це front, його ми вже перевірили
    int current = (front + 1) % MAX_SIZE;

    while (current != (rear + 1) % MAX_SIZE && priorities[current] >= newPriority) {
        logicalPos++;
        current = (current + 1) % MAX_SIZE;
    }

    // current тепер вказує на перший елемент з меншим пріоритетом
    // (або на rear+1, якщо всі більші)

    // Зсуваємо всі елементи від поточної позиції до rear на 1 вправо
    int shiftPos = rear;
    while (shiftPos != current) {
        int nextPos = (shiftPos + 1) % MAX_SIZE;
        int prevPos = (shiftPos - 1 + MAX_SIZE) % MAX_SIZE;

        // Це складний момент — потрібно зсувати не всю чергу,
        // а тільки частину від current до rear
        data[nextPos] = data[shiftPos];
        priorities[nextPos] = priorities[shiftPos];

        if (shiftPos == current) break;
        shiftPos = (shiftPos - 1 + MAX_SIZE) % MAX_SIZE;
    }

    // Спрощений варіант зсуву для "середнього" випадку:
    // Проходимо від rear до current і копіюємо елементи
    int from = rear;
    int to = (rear + 1) % MAX_SIZE;

    while (from != (current - 1 + MAX_SIZE) % MAX_SIZE) {
        data[to] = data[from];
        priorities[to] = priorities[from];
        to = from;
        from = (from - 1 + MAX_SIZE) % MAX_SIZE;
    }

    // Вставляємо новий елемент
    data[current] = value;
    priorities[current] = newPriority;
    rear = (rear + 1) % MAX_SIZE;
    count++;

    cout << "Елемент " << value << " (пріоритет: " << newPriority << ") додано до черги." << endl;
}

// Видалення елемента з початку черги (без зсуву!)
int PriorityQueue::remove() {
    if (isEmpty()) {
        cout << "Черга порожня! Неможливо видалити елемент." << endl;
        return INT_MIN;
    }

    int removedValue = data[front];

    // Якщо це був останній елемент
    if (count == 1) {
        front = -1;
        rear = -1;
    }
    else {
        // Просто рухаємо front вперед (циклічно)
        front = (front + 1) % MAX_SIZE;
    }

    count--;
    cout << "Видалено елемент: " << removedValue << endl;
    return removedValue;
}

// Вивід черги
void PriorityQueue::display() const {
    if (isEmpty()) {
        cout << "Черга порожня." << endl;
        return;
    }

    cout << "\n==============================" << endl;
    cout << "   Поточна черга з пріоритетом" << endl;
    cout << "==============================" << endl;
    cout << setw(10) << "Позиція" << setw(12) << "Елемент" << setw(14) << "Пріоритет" << endl;
    cout << "------------------------------" << endl;

    int current = front;
    int pos = 0;

    // Проходимо від front до rear циклічно
    for (int i = 0; i < count; i++) {
        cout << setw(10) << pos << setw(12) << data[current]
            << setw(14) << priorities[current] << endl;
        current = (current + 1) % MAX_SIZE;
        pos++;
    }

    cout << "==============================" << endl;
    cout << "front = " << front << ", rear = " << rear << ", count = " << count << endl;
}

// Поточний розмір
int PriorityQueue::getSize() const {
    return count;
}