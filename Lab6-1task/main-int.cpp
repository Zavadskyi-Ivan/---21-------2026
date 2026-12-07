#include <iostream>
#include "tree-int.h"
#if defined(_WIN32)
#include <windows.h>
#endif

int main() {
#if defined(_WIN32)
    // Встановити кодування консолі в UTF-8 для вузького виводу через std::cout
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    IntNode* root = nullptr;

    // Масив для тестування (тут є числа на 5, і парні/непарні)
    int data[] = { 20, 15, 25, 13, 18, 22, 28 };
    for (int x : data) {
        root = insertNode(root, x);
    }
    std::cout << "Початкове дерево (зворотний обхід):\n";
    postOrderPrint(root);
    std::cout << "\n\n";

    std::cout << "Перевірка умови завдання №2:\n";
    printSpecialNodes(root);
    std::cout << "\n";

    std::cout << "Виконання завдання №1 (заміна ...5 на 0):\n";
    replaceFivesWithZero(root);

    std::cout << "Дерево після зміни:\n";
    postOrderPrint(root);
    std::cout << "\n";

    freeTree(root);
    return 0;
}