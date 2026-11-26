
#include <iostream>
#include <string>
#include <climits>
#include <clocale>
#include <cstdlib>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;

    Node(int value) {
        key = value;
        left = nullptr;
        right = nullptr;
    }
};

int created = 0;
int freed = 0;
int nodeCount = 0;

Node* makeNode(int key) {
    created++;
    nodeCount++;
    return new Node(key);
}

void freeNode(Node* node) {
    if (node != nullptr) {
        delete node;
        freed++;
        nodeCount--;
    }
}

void clearTree(Node*& root) {
    if (root == nullptr) return;

    clearTree(root->left);
    clearTree(root->right);
    freeNode(root);
    root = nullptr;
}

void inorder(Node* root) {
    if (root == nullptr) return;

    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int countNodes(Node* root) {
    if (root == nullptr) return 0;

    return 1 + countNodes(root->left) + countNodes(root->right);
}

int height(Node* root) {
    if (root == nullptr) return 0;

    int left = height(root->left);
    int right = height(root->right);

    return 1 + (left > right ? left : right);
}

// Завдання 1. Перевірка властивостей дерева

bool checkBST(Node* root, long long min, long long max) {
    if (root == nullptr) return true;

    if (root->key <= min || root->key >= max)
        return false;

    return checkBST(root->left, min, root->key) &&
        checkBST(root->right, root->key, max);
}

bool checkCycles(Node* root, Node** seen, int& size) {
    if (root == nullptr) return true;

    for (int i = 0; i < size; i++) {
        if (seen[i] == root)
            return false;
    }

    if (size >= 1000)
        return false;

    seen[size++] = root;

    return checkCycles(root->left, seen, size) &&
        checkCycles(root->right, seen, size);
}

bool validTree(Node* root) {
    Node* seen[1000];
    int size = 0;

    return checkCycles(root, seen, size) &&
        checkBST(root, LLONG_MIN, LLONG_MAX) &&
        created - freed == nodeCount;
}

void showTree(Node* root) {
    cout << "Симетричний обхід: ";
    inorder(root);

    cout << "\nКількість вузлів: " << countNodes(root);
    cout << "\nВисота дерева: " << height(root);
    cout << "\nПеревірка дерева: "
        << (validTree(root) ? "успішна" : "помилка") << "\n";
}

// Завдання 2. Пошук ключа

Node* searchIterative(Node* root, int key,
    int& comparisons, string& path) {
    comparisons = 0;
    path = "";

    while (root != nullptr) {
        comparisons++;

        if (!path.empty())
            path += " -> ";

        path += to_string(root->key);

        if (root->key == key)
            return root;

        if (key < root->key)
            root = root->left;
        else
            root = root->right;
    }

    return nullptr;
}

Node* searchRecursive(Node* root, int key,
    int& comparisons, string& path) {
    if (root == nullptr)
        return nullptr;

    comparisons++;

    if (!path.empty())
        path += " -> ";

    path += to_string(root->key);

    if (root->key == key)
        return root;

    if (key < root->key)
        return searchRecursive(root->left, key, comparisons, path);

    return searchRecursive(root->right, key, comparisons, path);
}

// Завдання 3. Вставлення

bool insertNode(Node*& root, int key) {
    Node** current = &root;

    while (*current != nullptr) {
        if ((*current)->key == key)
            return false;

        if (key < (*current)->key)
            current = &(*current)->left;
        else
            current = &(*current)->right;
    }

    *current = makeNode(key);
    return true;
}

// Завдання 4, 5, 6. Видалення вузлів

int removeMin(Node*& root) {
    if (root->left == nullptr) {
        Node* temp = root;
        int key = root->key;

        root = root->right;
        freeNode(temp);

        return key;
    }

    return removeMin(root->left);
}

bool deleteNode(Node*& root, int key) {
    if (root == nullptr)
        return false;

    if (key < root->key)
        return deleteNode(root->left, key);

    if (key > root->key)
        return deleteNode(root->right, key);

    // Видалення листка
    if (root->left == nullptr && root->right == nullptr) {
        freeNode(root);
        root = nullptr;
    }
    // Видалення вузла з одним нащадком
    else if (root->left == nullptr || root->right == nullptr) {
        Node* temp = root;

        root = (root->left != nullptr)
            ? root->left : root->right;

        freeNode(temp);
    }
    // Видалення вузла з двома нащадками
    else {
        root->key = removeMin(root->right);
    }

    return true;
}

void buildTree(Node*& root, const int values[], int size) {
    for (int i = 0; i < size; i++)
        insertNode(root, values[i]);
}

// Завдання 7. Автоматичні тести

void runTest(int number, const string& name, bool result) {
    cout << "Тест " << number << ": " << name << " - "
        << (result ? "УСПІШНО" : "ПОМИЛКА") << "\n";
}

void automatedTests() {
    cout << "\nЗавдання 7. Автоматична перевірка після операції\n";

    int testNumber = 0;
    int comparisons;
    string path;

    {
        Node* r = nullptr;
        runTest(++testNumber, "Порожнє дерево", validTree(r));
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        runTest(++testNumber, "Вставлення одного вузла",
            validTree(r) && countNodes(r) == 1);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);
        insertNode(r, 15);

        int n = 0;
        runTest(++testNumber, "Пошук наявного ключа",
            searchIterative(r, 5, n, path) != nullptr);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);

        int n = 0;
        runTest(++testNumber, "Пошук відсутнього ключа",
            searchIterative(r, 20, n, path) == nullptr);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);

        bool result = !insertNode(r, 10) && countNodes(r) == 1;
        runTest(++testNumber, "Повторне вставлення ключа", result);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        bool result = insertNode(r, 7) && r->key == 7;

        runTest(++testNumber, "Вставлення в порожнє дерево", result);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);

        bool result = !deleteNode(r, 99) && countNodes(r) == 2;
        runTest(++testNumber, "Видалення відсутнього ключа", result);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);
        insertNode(r, 15);

        deleteNode(r, 5);

        runTest(++testNumber, "Видалення листка",
            validTree(r) && countNodes(r) == 2);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);
        insertNode(r, 3);

        deleteNode(r, 5);

        runTest(++testNumber, "Видалення вузла з одним нащадком",
            validTree(r) && countNodes(r) == 2);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);
        insertNode(r, 15);
        insertNode(r, 12);
        insertNode(r, 18);

        deleteNode(r, 10);

        runTest(++testNumber, "Видалення вузла з двома нащадками",
            validTree(r) && r->key == 12);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 50);
        insertNode(r, 30);
        insertNode(r, 70);
        insertNode(r, 60);
        insertNode(r, 65);

        deleteNode(r, 50);

        runTest(++testNumber, "Наступник має одного нащадка",
            validTree(r) && r->key == 60);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);

        deleteNode(r, 10);

        runTest(++testNumber, "Видалення кореня з одним нащадком",
            validTree(r) && r->key == 5);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);

        deleteNode(r, 10);

        runTest(++testNumber, "Видалення останнього вузла",
            r == nullptr && validTree(r));
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);
        insertNode(r, 15);

        deleteNode(r, 10);
        deleteNode(r, 5);
        deleteNode(r, 15);

        runTest(++testNumber, "Послідовне видалення вузлів",
            r == nullptr && validTree(r));
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);
        insertNode(r, 15);

        clearTree(r);

        runTest(++testNumber, "Очищення дерева",
            r == nullptr && validTree(r));
    }

    {
        Node* r = nullptr;
        insertNode(r, 20);
        insertNode(r, 10);

        bool result = validTree(r) && countNodes(r) == 2;
        runTest(++testNumber, "Повторне створення дерева", result);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        int a[] = { 10, 5, 15, 3, 7, 12, 18 };
        buildTree(r, a, 7);

        runTest(++testNumber, "Перевірка порядку елементів",
            validTree(r) && countNodes(r) == 7);
        clearTree(r);
    }

    {
        Node* r = makeNode(10);
        r->left = makeNode(15);

        runTest(++testNumber, "Виявлення порушення порядку",
            !checkBST(r, LLONG_MIN, LLONG_MAX));
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);
        insertNode(r, 15);

        int n = 0;
        runTest(++testNumber, "Рекурсивний пошук",
            searchRecursive(r, 15, n, path) != nullptr);
        clearTree(r);
    }

    {
        Node* r = nullptr;
        insertNode(r, 10);
        insertNode(r, 5);
        insertNode(r, 15);

        int n = 0;
        runTest(++testNumber, "Ітеративний пошук",
            searchIterative(r, 10, n, path) != nullptr);
        clearTree(r);
    }

    cout << "Усього тестів: " << testNumber << "\n";
}

// Завдання 8. Експеримент із формою дерева

void experiment(const string& name, const int values[], int size) {
    Node* root = nullptr;
    buildTree(root, values, size);

    int comparisons;
    string path;

    searchIterative(root, 15, comparisons, path);
    int present = comparisons;

    searchIterative(root, 100, comparisons, path);
    int absent = comparisons;

    cout << "\n" << name << "\n";
    cout << "Висота: " << height(root) << "\n";
    cout << "Порівняння для 15: " << present << "\n";
    cout << "Порівняння для 100: " << absent << "\n";

    clearTree(root);
}

int main() {
    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF8");

    Node* root = nullptr;

    int values[] = { 48, 22, 68, 12, 33, 58, 79 };
    buildTree(root, values, 7);

    // Завдання 1
    cout << "Завдання 1. Перевірка властивості дерева пошуку\n";
    showTree(root);

    // Завдання 2
    cout << "\nЗавдання 2. Пошук ключа\n";

    int comparisons;
    string path;

    Node* found = searchIterative(root, 79, comparisons, path);

    cout << "Ітеративний пошук 79: "
        << (found ? "знайдено" : "не знайдено");
    cout << "\nШлях: " << path;
    cout << "\nПорівнянь: " << comparisons << "\n";

    found = searchRecursive(root, 79, comparisons, path);

    cout << "Рекурсивний пошук 79: "
        << (found ? "знайдено" : "не знайдено");
    cout << "\nШлях: " << path;
    cout << "\nПорівнянь: " << comparisons << "\n";

    found = searchRecursive(root, 100, comparisons, path);

    cout << "Пошук 100: "
        << (found ? "знайдено" : "не знайдено");
    cout << "\nШлях: " << path;
    cout << "\nПорівнянь: " << comparisons << "\n";

    // Завдання 3
    cout << "\nЗавдання 3. Вставлення\n";

    cout << "Вставлення 61: "
        << (insertNode(root, 61) ? "виконано" : "відхилено")
        << "\n";

    showTree(root);

    // Завдання 4
    cout << "\nЗавдання 4. Видалення листка\n";

    Node* leafTree = nullptr;
    int a[] = { 50, 30, 70, 20, 40 };

    buildTree(leafTree, a, 5);
    deleteNode(leafTree, 20);
    showTree(leafTree);
    clearTree(leafTree);

    // Завдання 5
    cout << "\nЗавдання 5. Видалення вузла з одним нащадком\n";

    Node* oneTree = nullptr;
    int b[] = { 50, 30, 70, 60 };

    buildTree(oneTree, b, 4);
    deleteNode(oneTree, 70);
    showTree(oneTree);
    clearTree(oneTree);

    // Завдання 6
    cout << "\nЗавдання 6. Видалення вузла з двома нащадками\n";

    deleteNode(root, 48);
    showTree(root);

    // Завдання 7
    automatedTests();

    // Завдання 8
    cout << "\nЗавдання 8. Експеримент із формою дерева\n";

    int balanced[] = { 15, 10, 20, 5, 12, 18, 25 };
    int increasing[] = { 5, 10, 15, 20, 25 };
    int mixed[] = { 15, 5, 20, 10, 25, 12, 18 };

    experiment("Майже збалансоване дерево", balanced, 7);
    experiment("Послідовне зростання ключів", increasing, 5);
    experiment("Змішана послідовність", mixed, 7);

    clearTree(root);

    // Перевірка пам'яті
    cout << "\nПеревірка пам'яті\n";
    cout << "Створено вузлів: " << created << "\n";
    cout << "Звільнено вузлів: " << freed << "\n";
    cout << "Активних вузлів: " << nodeCount << "\n";

    cout << "Баланс пам'яті: "
        << (created == freed && nodeCount == 0
            ? "правильний" : "помилка") << "\n";

    return 0;
}
