#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

typedef enum {
    RED,
    BLACK
} Color;

typedef struct RBNode {
    int key;
    Color color;
    struct RBNode* left;
    struct RBNode* right;
    struct RBNode* parent;
} RBNode;

RBNode* nullNode;

void initTree() {
    nullNode = (RBNode*)malloc(sizeof(RBNode));

    nullNode->color = BLACK;
    nullNode->left = nullNode;
    nullNode->right = nullNode;
    nullNode->parent = nullNode;
}

RBNode* newNode(int value) {
    RBNode* node = (RBNode*)malloc(sizeof(RBNode));

    node->key = value;
    node->color = RED;
    node->left = nullNode;
    node->right = nullNode;
    node->parent = nullNode;

    return node;
}

RBNode* findNode(RBNode* root, int value) {
    while (root != nullNode) {
        if (value == root->key)
            return root;

        if (value < root->key)
            root = root->left;
        else
            root = root->right;
    }

    return nullNode;
}

RBNode* minimum(RBNode* node) {
    while (node->left != nullNode) {
        node = node->left;
    }

    return node;
}

void rotateLeft(RBNode** root, RBNode* node) {
    RBNode* temp = node->right;

    node->right = temp->left;

    if (temp->left != nullNode) {
        temp->left->parent = node;
    }

    temp->parent = node->parent;

    if (node->parent == nullNode) {
        *root = temp;
    }
    else if (node == node->parent->left) {
        node->parent->left = temp;
    }
    else {
        node->parent->right = temp;
    }

    temp->left = node;
    node->parent = temp;
}

void rotateRight(RBNode** root, RBNode* node) {
    RBNode* temp = node->left;

    node->left = temp->right;

    if (temp->right != nullNode) {
        temp->right->parent = node;
    }

    temp->parent = node->parent;

    if (node->parent == nullNode) {
        *root = temp;
    }
    else if (node == node->parent->right) {
        node->parent->right = temp;
    }
    else {
        node->parent->left = temp;
    }

    temp->right = node;
    node->parent = temp;
}

void balanceInsert(RBNode** root, RBNode* node) {
    while (node->parent->color == RED) {
        if (node->parent == node->parent->parent->left) {
            RBNode* uncle = node->parent->parent->right;

            if (uncle->color == RED) {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            }
            else {
                if (node == node->parent->right) {
                    node = node->parent;
                    rotateLeft(root, node);
                }

                node->parent->color = BLACK;
                node->parent->parent->color = RED;

                rotateRight(root, node->parent->parent);
            }
        }
        else {
            RBNode* uncle = node->parent->parent->left;

            if (uncle->color == RED) {
                node->parent->color = BLACK;
                uncle->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            }
            else {
                if (node == node->parent->left) {
                    node = node->parent;
                    rotateRight(root, node);
                }

                node->parent->color = BLACK;
                node->parent->parent->color = RED;

                rotateLeft(root, node->parent->parent);
            }
        }
    }

    (*root)->color = BLACK;
}

void addNode(RBNode** root, int value) {
    RBNode* node = newNode(value);
    RBNode* parent = nullNode;
    RBNode* current = *root;

    while (current != nullNode) {
        parent = current;

        if (value < current->key) {
            current = current->left;
        }
        else {
            current = current->right;
        }
    }

    node->parent = parent;

    if (parent == nullNode) {
        *root = node;
    }
    else if (value < parent->key) {
        parent->left = node;
    }
    else {
        parent->right = node;
    }
    balanceInsert(root, node);
}

void replaceNode(RBNode** root, RBNode* oldNode, RBNode* newNode)
{
    if (oldNode->parent == nullNode) {
        *root = newNode;
    }
    else {
        if (oldNode == oldNode->parent->left) {
            oldNode->parent->left = newNode;
        }
        else {
            oldNode->parent->right = newNode;
        }
    }

    newNode->parent = oldNode->parent;
}

void balanceDelete(RBNode** root, RBNode* node)
{
    while (node != *root && node->color == BLACK) {
        if (node == node->parent->left) {
            RBNode* brother = node->parent->right;

            if (brother->color == RED) {
                brother->color = BLACK;
                node->parent->color = RED;
                rotateLeft(root, node->parent);
                brother = node->parent->right;
            }

            if (brother->left->color == BLACK && brother->right->color == BLACK) {
                brother->color = RED;
                node = node->parent;
            }
            else {
                if (brother->right->color == BLACK) {
                    brother->left->color = BLACK;
                    brother->color = RED;
                    rotateRight(root, brother);
                    brother = node->parent->right;
                }

                brother->color = node->parent->color;
                node->parent->color = BLACK;
                brother->right->color = BLACK;

                rotateLeft(root, node->parent);

                node = *root;
            }
        }
        else {
            RBNode* brother = node->parent->left;

            if (brother->color == RED) {
                brother->color = BLACK;
                node->parent->color = RED;
                rotateRight(root, node->parent);
                brother = node->parent->left;
            }

            if (brother->left->color == BLACK && brother->right->color == BLACK) {
                brother->color = RED;
                node = node->parent;
            }
            else {
                if (brother->left->color == BLACK) {
                    brother->right->color = BLACK;
                    brother->color = RED;
                    rotateLeft(root, brother);
                    brother = node->parent->left;
                }

                brother->color = node->parent->color;
                node->parent->color = BLACK;
                brother->left->color = BLACK;

                rotateRight(root, node->parent);

                node = *root;
            }
        }
    }

    node->color = BLACK;
}

void removeNode(RBNode** root, int value) {
    RBNode* deleteNode = findNode(*root, value);

    if (deleteNode == nullNode) {
        printf("Элемент отсутствует.\n");
        return;
    }

    RBNode* replace = deleteNode;
    RBNode* child;

    Color oldColor = replace->color;

    if (deleteNode->left == nullNode) {
        child = deleteNode->right;
        replaceNode(root, deleteNode, deleteNode->right);
    }
    else {
        if (deleteNode->right == nullNode) {
            child = deleteNode->left;
            replaceNode(root, deleteNode, deleteNode->left);
        }
        else {
            replace = minimum(deleteNode->right);
            oldColor = replace->color;

            child = replace->right;

            if (replace->parent == deleteNode) {
                child->parent = replace;
            }
            else {
                replaceNode(root, replace, replace->right);

                replace->right = deleteNode->right;
                replace->right->parent = replace;
            }

            replaceNode(root, deleteNode, replace);

            replace->left = deleteNode->left;
            replace->left->parent = replace;
            replace->color = deleteNode->color;
        }
    }

    free(deleteNode);

    if (oldColor == BLACK) {
        balanceDelete(root, child);
    }
}

void printTree(RBNode* root, int level) {
    int i;

    if (root == nullNode) {
        return;
    }

    level += 8;

    printTree(root->right, level);

    printf("\n");

    for (i = 8; i < level; i++) {
        printf(" ");
    }

    printf("%d", root->key);

    if (root->color == RED) {
        printf("(R)\n");
    }
    else {
        printf("(B)\n");
    }

    printTree(root->left, level);
}

int main() {
    setlocale(LC_ALL, "Russian");

    initTree();

    RBNode* root = nullNode;

    int menu;
    int value;

    do {
        printf("\n");
        printf("1. Добавить элемент\n");
        printf("2. Найти элемент\n");
        printf("3. Удалить элемент\n");
        printf("4. Показать дерево\n");
        printf("0. Выход\n");

        printf("Выберите пункт: ");
        scanf_s("%d", &menu);

        switch (menu) {
        case 1: {
            printf("Введите значение: ");
            scanf_s("%d", &value);

            addNode(&root, value);

            printf("Элемент успешно добавлен.\n");
            break;
        }

        case 2: {
            printf("Введите значение: ");
            scanf_s("%d", &value);

            if (findNode(root, value) != nullNode) {
                printf("Элемент найден.\n");
            }
            else {
                printf("Элемент не найден.\n");
            }

            break;
        }

        case 3: {
            printf("Введите значение: ");
            scanf_s("%d", &value);

            removeNode(&root, value);

            break;
        }

        case 4: {
            if (root == nullNode) {
                printf("Дерево пустое.\n");
            }
            else {
                printTree(root, 0);
            }

            break;
        }

        case 0: {
            printf("Программа завершена.\n");
            break;
        }

        default: {
            printf("Такого пункта меню нет.\n");
            break;
        }
        }

    } while (menu != 0);

    return 0;
}

