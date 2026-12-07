#ifndef STUD_STRUCT_H
#define STUD_STRUCT_H

// Максимальні розміри
#define ARR_SIZE 30          // максимальна кількість студентів у списку
#define FIO_SIZE 24          // максимальна довжина ПІБ
#define GR_SIZE 8            // максимальна довжина назви групи
#define MAX_GRADES_AMOUNT 10 // максимальна кількість оцінок

// Структура "Студент"
struct stud {
    unsigned long int id = 0;                 // унікальний ідентифікатор
    char fio[FIO_SIZE] = "";                  // прізвище, ім'я, по батькові
    char group[GR_SIZE] = "MIT-11";           // група
    unsigned int grades[MAX_GRADES_AMOUNT] = { 0 }; // масив оцінок
    float avgPoints = 0;                       // середній бал
    unsigned int rating = 0;                   // рейтинг (позиція у списку)
};

// Структура "Список студентів"
struct stud_list {
    stud students[ARR_SIZE];   // масив студентів
    unsigned int amount = 0;    // поточна кількість студентів
    unsigned long int id_counter = 1; // лічильник для нових ID
};

// Прототипи функцій

// Генерація випадкових оцінок для студента (повертає середній бал)
float grades_random_generation(stud& el);

// Виведення інформації про одного студента
void print_student(const stud& el);

// Виведення всього списку студентів
void print_students(const stud_list& lst);

// Видалення студента за ID (повертає true, якщо успішно)
bool del_student(stud_list& lst, unsigned long int id);

// Пошук індексу студента за ID (повертає індекс або -1, якщо не знайдено)
int index_by_id(const stud_list& lst, unsigned long int id);

// Оновлення рейтингу студентів (сортування за середнім балом)
void update_rating(stud_list& lst);

// Виведення студентів у порядку рейтингу
void print_rating(const stud_list& lst);

#endif // STUD_STRUCT_H#pragma once
