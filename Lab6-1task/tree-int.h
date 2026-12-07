#ifndef TREE_INT_H
#define TREE_INT_H

// Структура вузла для цілих чисел
struct IntNode {
    int data;
    IntNode* left;
    IntNode* right;
};

// Прототипи функцій
IntNode* createNode(int value);
IntNode* insertNode(IntNode* root, int value);
void postOrderPrint(IntNode* root);
void freeTree(IntNode* root);

// Функції Варіанту 8
void replaceFivesWithZero(IntNode* root);
int countOddNodes(IntNode* root);
int countEvenNodes(IntNode* root);
void printSpecialNodes(IntNode* root);

#endif // TREE_INT_H
