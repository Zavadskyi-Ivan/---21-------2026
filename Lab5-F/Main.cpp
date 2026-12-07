#include <iostream>
#include <clocale>
#include "header.h"

using namespace std;

int main() {
    // Налаштування локалі для коректного виводу кирилиці
    setlocale(LC_ALL, "uk_UA.UTF-8");

    PriorityQueue pq;

    int choice;
    int value;

    cout << "========================================" << endl;
    cout << "  Черга з пріоритетом (Варіант 8)" << endl;
    cout << "  Пріоритет - перша цифра числа" << endl;
    cout << "  Основа - статичний масив" << endl;
    cout << "========================================" << endl;

    do {
        cout << "\nМеню:" << endl;
        cout << "1. Додати елемент" << endl;
        cout << "2. Видалити елемент (з початку)" << endl;
        cout << "3. Показати чергу" << endl;
        cout << "4. Показати кількість елементів" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Введіть ціле число: ";
            cin >> value;
            pq.insert(value);
            break;
        case 2:
            pq.remove();
            break;
        case 3:
            pq.display();
            break;
        case 4:
            cout << "Кількість елементів у черзі: " << pq.getSize() << endl;
            break;
        case 0:
            cout << "Завершення програми. До побачення!" << endl;
            break;
        default:
            cout << "Невірний вибір! Спробуйте ще раз." << endl;
        }
    } while (choice != 0);

    return 0;
}