#include "stud_struct.h"
#include <iostream>
#include <cstdlib>   // для rand(), srand()
#include <ctime>     // для time()
#include <cstring>   // для strcmp()
#include <algorithm> // для swap (C++11)
using namespace std;

// Генерація випадкових оцінок для студента
float grades_random_generation(stud& el) {
    srand(time(nullptr) + el.id); // ініціалізація генератора з урахуванням ID
    int gradeCount = rand() % MAX_GRADES_AMOUNT + 1; // випадкова кількість оцінок (1-10)
    float sum = 0;
    for (int i = 0; i < MAX_GRADES_AMOUNT; i++) {
        if (i < gradeCount) {
            el.grades[i] = rand() % 5 + 1; // оцінки від 1 до 5
            sum += el.grades[i];
        }
        else {
            el.grades[i] = 0; // решта нулі
        }
    }
    el.avgPoints = sum / gradeCount; // середній бал
    return el.avgPoints;
}

// Виведення інформації про одного студента
void print_student(const stud& el) {
    cout << "ID: " << el.id << "\n";
    cout << "ПІБ: " << el.fio << "\n";
    cout << "Група: " << el.group << "\n";
    cout << "Оцінки: ";
    for (int i = 0; i < MAX_GRADES_AMOUNT; i++) {
        if (el.grades[i] != 0) cout << el.grades[i] << " ";
    }
    cout << "\nСередній бал: " << el.avgPoints << "\n";
    cout << "Рейтинг: " << el.rating << "\n";
    cout << "------------------------\n";
}

// Виведення всього списку студентів
void print_students(const stud_list& lst) {
    if (lst.amount == 0) {
        cout << "Список студентів порожній.\n";
        return;
    }
    for (unsigned int i = 0; i < lst.amount; i++) {
        print_student(lst.students[i]);
    }
}

// Видалення студента за ID
bool del_student(stud_list& lst, unsigned long int id) {
    int index = index_by_id(lst, id);
    if (index == -1) return false; // не знайдено

    // зсуваємо всіх наступних студентів вліво
    for (unsigned int i = index; i < lst.amount - 1; i++) {
        lst.students[i] = lst.students[i + 1];
    }
    lst.amount--;
    return true;
}

// Пошук індексу студента за ID
int index_by_id(const stud_list& lst, unsigned long int id) {
    for (unsigned int i = 0; i < lst.amount; i++) {
        if (lst.students[i].id == id) return i;
    }
    return -1;
}

// Оновлення рейтингу (сортування за середнім балом)
void update_rating(stud_list& lst) {
    // Просте сортування бульбашкою за спаданням середнього балу
    for (unsigned int i = 0; i < lst.amount - 1; i++) {
        for (unsigned int j = 0; j < lst.amount - i - 1; j++) {
            if (lst.students[j].avgPoints < lst.students[j + 1].avgPoints) {
                swap(lst.students[j], lst.students[j + 1]);
            }
        }
    }
    // Присвоюємо рейтинг (1 — найвищий бал)
    for (unsigned int i = 0; i < lst.amount; i++) {
        lst.students[i].rating = i + 1;
    }
}

// Виведення студентів у порядку рейтингу
void print_rating(const stud_list& lst) {
    if (lst.amount == 0) {
        cout << "Немає студентів для рейтингу.\n";
        return;
    }
    cout << "Рейтинг студентів:\n";
    for (unsigned int i = 0; i < lst.amount; i++) {
        cout << lst.students[i].rating << ". ";
        cout << lst.students[i].fio << " (група " << lst.students[i].group << ") — ";
        cout << "сер. бал: " << lst.students[i].avgPoints << "\n";
    }
}