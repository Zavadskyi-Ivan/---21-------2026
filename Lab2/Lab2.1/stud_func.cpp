#include "stud_struct.h"
#include <iostream>
#include <cstring>
using namespace std;

int main() {
    stud_list list; // створюємо список

    // Додаємо кількох студентів вручну
    // (У реальному коді можна зробити функцію add_student)

    // Студент 1
    stud s1;
    s1.id = list.id_counter++;
    strcpy_s(s1.fio, "Іванов Іван Іванович");
    strcpy_s(s1.group, "MIT-11");
    grades_random_generation(s1);
    list.students[list.amount++] = s1;

    // Студент 2
    stud s2;
    s2.id = list.id_counter++;
    strcpy_s(s2.fio, "Петров Петро Петрович");
    strcpy_s(s2.group, "MIT-12");
    grades_random_generation(s2);
    list.students[list.amount++] = s2;

    // Виводимо весь список
    cout << "=== Початковий список ===\n";
    print_students(list);

    // Оновлюємо рейтинг
    update_rating(list);

    // Виводимо рейтинг
    cout << "\n=== Рейтинг студентів ===\n";
    print_rating(list);

    // Видаляємо студента з ID = 1 (якщо існує)
    if (del_student(list, 1)) {
        cout << "\nСтудента з ID=1 видалено.\n";
    }
    else {
        cout << "\nСтудента з ID=1 не знайдено.\n";
    }

    // Виводимо оновлений список
    cout << "\n=== Після видалення ===\n";
    print_students(list);

    return 0;
}