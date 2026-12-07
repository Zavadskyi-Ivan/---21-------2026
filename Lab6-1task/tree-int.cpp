#include "tree-int.h"
#include <iostream>
#include <cmath> // для abs()

// Створення нового вузла
IntNode* createNode(int value) {
    IntNode* newNode = new IntNode;
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    return newNode;
}

// Вставка вузла (створюємо дерево пошуку для зручності тесту)
IntNode* insertNode(IntNode* root, int value) {
    if (root == nullptr) return createNode(value);
    if (value < root->data) {
        root->left = insertNode(root->left, value);
    }
    else {
        root->right = insertNode(root->right, value);
    }
    return root;
}

// Зворотний обхід (Зліва -> Справа -> Корінь)
void postOrderPrint(IntNode* root) {
    if (root == nullptr) return;
    postOrderPrint(root->left);
    postOrderPrint(root->right);
    std::cout << root->data << " ";
}

// №1: Заміна елементів, що закінчуються на 5, на 0
void replaceFivesWithZero(IntNode* root) {
    if (root == nullptr) return;

    // Використовуємо зворотний обхід, як вимагає варіант
    replaceFivesWithZero(root->left);
    replaceFivesWithZero(root->right);

    if (std::abs(root->data) % 10 == 5) {
        root->data = 0;
    }
}

// Допоміжна функція підрахунку непарних
int countOddNodes(IntNode* root) {
    if (root == nullptr) return 0;
    int isOdd = (std::abs(root->data) % 2 != 0) ? 1 : 0;
    return isOdd + countOddNodes(root->left) + countOddNodes(root->right);
}

// Допоміжна функція підрахунку парних
int countEvenNodes(IntNode* root) {
    if (root == nullptr) return 0;
    int isEven = (std::abs(root->data) % 2 == 0) ? 1 : 0;
    return isEven + countEvenNodes(root->left) + countEvenNodes(root->right);
}

// №2: Друк вузлів, де (непарні зліва == парні справа)
void printSpecialNodes(IntNode* root) {
    if (root == nullptr) return;

    int oddInLeft = countOddNodes(root->left);
    int evenInRight = countEvenNodes(root->right);

    if (oddInLeft == evenInRight) {
        std::cout << "Вузол [" << root->data << "] підходить (Непарних зліва: "
            << oddInLeft << ", Парних справа: " << evenInRight << ")\n";
    }

    printSpecialNodes(root->left);
    printSpecialNodes(root->right);
}

// Очищення пам'яті
void freeTree(IntNode* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}