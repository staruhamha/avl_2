#include <iostream>
#include <chrono>
#include <random>
#include <fstream>

using namespace std;

void clear() {
    system("cls");
}

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;
};

int max(int a, int b) {
    if (a > b) return a;
    else return b;
}

int getHeight(Node* n) {
    if (n != nullptr) {
        return n->height;
    }
    else {
        return 0;
    }
}


int getBalance(Node* n) {
    if (n != nullptr) {
        int leftHeight = getHeight(n->left);
        int rightHeight = getHeight(n->right);
        return leftHeight - rightHeight;
    }
    else {
        return 0;
    }
}


Node* rightRotation(Node* y) {
    Node* x = y->left;
    Node* t = x->right;
    x->right = y;
    y->left = t;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    return x; 
}

Node* leftRotation(Node* y) {
    Node* x = y->right;
    Node* t = x->left;
    x->left = y;
    y->right = t;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    return x; 
}

Node* insert(Node* node, int key) {
    if (node == nullptr) {
        Node* newNode = new Node();
        newNode->key = key;
        newNode->height = 1;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }

    if (key < node->key) {
        node->left = insert(node->left, key);
    }
    else if (key > node->key) {
        node->right = insert(node->right, key);
    }
    else {
        return node;
    }

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && key < node->left->key) {
        return rightRotation(node);
    }

    if (balance < -1 && key > node->right->key) {
        return leftRotation(node);
    }

    if (balance > 1 && key > node->left->key) {
        node->left = leftRotation(node->left);
        return rightRotation(node);
    }

    if (balance < -1 && key < node->right->key) {
        node->right = rightRotation(node->right);
        return leftRotation(node);
    }
    return node;
}

Node* minValueNode(Node* node) {
    Node* current = node;
    while (current->left) current = current->left;
    return current;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr) {
        return root;
    }
    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    }
    else
    {
        if (root->left == nullptr || root->right == nullptr)
        {
            Node* temp;
            if (root->left != nullptr)
            {
                temp = root->left;
            }
            else
            {
                temp = root->right;
            }
            if (temp == nullptr)
            {
                temp = root;
                root = nullptr;
            }
            else
            {
                *root = *temp;
            }
            delete temp;
        }
        else
        {
            Node* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
    }
    if (root == nullptr)
    {
        return root;
    }
    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int balance = getBalance(root);
    if (balance > 1 && getBalance(root->left) >= 0)
    {
        return rightRotation(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0)
    {
        return leftRotation(root);
    }
    if (balance > 1 && getBalance(root->left) < 0)
    {
        root->left = leftRotation(root->left);
        return rightRotation(root);
    }
    if (balance < -1 && getBalance(root->right) > 0)
    {
        root->right = rightRotation(root->right);
        return leftRotation(root);
    }
    return root;
}

bool search(Node* root, int key)
{
    if (root == nullptr)
    {
        return false;
    }
    if (root->key == key)
    {
        return true;
    }
    if (key < root->key)
    {
        return search(root->left, key);
    }
    else
    {
        return search(root->right, key);
    }
}

void collectKeys(Node* root, ofstream& file)
{
    if (root == nullptr)
    {
        return;
    }
    file << root->key << " ";
    collectKeys(root->left, file);
    collectKeys(root->right, file);
}

void freeTree(Node* root)
{
    if (root == nullptr)
    {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

/*============*/

void printTree(Node* root, const char* tab = "", bool isRight = false, bool isRoot = true) {
    if (root == nullptr) {
        return;
    }
    if (root->right) {
        char tabRight[256];
        int i = 0;
        while (tab[i] != '\0' && i < 240) {
            tabRight[i] = tab[i];
            i++;
        }
        const char* append = (isRight || isRoot) ? "      " : "|     ";
        int j = 0;
        while (append[j] != '\0') {
            tabRight[i++] = append[j++];
        }

        tabRight[i] = '\0';

        printTree(root->right, tabRight, true, false);
    }
    cout << tab;
    if (isRoot) {
        cout << "--> ";
    }
    else {
        cout << (isRight ? " . --" : " ` --") << "> ";
    }
    cout << root->key << endl;
    if (root->left) {
        char tabLeft[256];
        int i = 0;
        while (tab[i] != '\0' && i < 240) {
            tabLeft[i] = tab[i];
            i++;
        }
        const char* append = (!isRight || isRoot) ? "      " : "|     ";
        int j = 0;
        while (append[j] != '\0') {
            tabLeft[i++] = append[j++];
        }
        tabLeft[i] = '\0';
        printTree(root->left, tabLeft, false, false);
    }
}

void printTreeToFile(Node* root, ofstream& file,
    const char* indent = "",
    bool isRight = false,
    bool isRoot = true) {
    if (root == nullptr) {
        return;
    }
    if (root->right) {
        char nextIndent[256];
        int i = 0;
        while (indent[i] != '\0' && i < 240) {
            nextIndent[i] = indent[i];
            i++;
        }
        const char* append = (isRight || isRoot) ? "      " : "|     ";
        int j = 0;
        while (append[j] != '\0') {
            nextIndent[i++] = append[j++];
        }
        nextIndent[i] = '\0';
        printTreeToFile(root->right, file, nextIndent, true, false);
    }
    file << indent;
    if (isRoot) {
        file << "--> ";
    }
    else {
        if (isRight) {
            file << " . --> ";
        }
        else {
            file << " ` --> ";
        }
    }
    file << root->key << "\n";
    if (root->left) {
        char nextIndent[256];
        int i = 0;
        while (indent[i] != '\0' && i < 240) {
            nextIndent[i] = indent[i];
            i++;
        }
        const char* append = (!isRight || isRoot) ? "      " : "|     ";
        int j = 0;
        while (append[j] != '\0') {
            nextIndent[i++] = append[j++];
        }
        nextIndent[i] = '\0';
        printTreeToFile(root->left, file, nextIndent, false, false);
    }
}

/*====================================*/

int main() {

    setlocale(LC_ALL, "Russian");
    Node* root = nullptr;
    bool exitProgram = false;
    while (!exitProgram) {
        clear();
        cout << "Ермаков. 5372. Практическая работа №4\n";
        cout << "AVL-ДЕРЕВЬЯ\n\n";

        cout << "1. Формирование AVL-дерева\n";
        cout << "2. Просмотр AVL-дерева\n";
        cout << "3. Скорость операций\n";
        cout << "4. Проверка сбалансированности\n";
        cout << "5. Генерация заданий\n";
        cout << "0. Выход\n\n";

        cout << "Выбор: ";
        int choice;
        cin >> choice;

        switch (choice) {
        case 1: {
            bool back = false;
            while (!back) {
                clear();
                cout << "ФОРМИРОВАНИЕ AVL-ДЕРЕВА\n\n";

                cout << "1. Случайное заполнение\n";
                cout << "2. Ввод вручную\n";
                cout << "0. Назад\n\n";

                cout << "Выбор: ";
                int createChoice;
                cin >> createChoice;
                switch (createChoice) {

                case 1: {
                    clear();
                    freeTree(root);
                    root = nullptr;
                    int N;
                    cout << "Введите количество элементов: ";
                    cin >> N;
                    srand(time(0));
                    auto start =
                        chrono::high_resolution_clock::now();
                    for (int i = 0; i < N; i++) {

                        int value = rand() % 199 - 99;

                        root = insert(root, value);
                    }
                    auto end =
                        chrono::high_resolution_clock::now();
                    cout << "\nAVL-дерево сформировано.\n";
                    cout << "Время формирования: "
                        << chrono::duration_cast
                        <chrono::microseconds>(end - start).count()
                        << " мкс\n";
                    cout << "\nНажмите Enter чтобы продолжить";
                    cin.ignore();
                    cin.get();
                    break;
                }
                case 2: {
                    clear();
                    freeTree(root);
                    root = nullptr;
                    int N;
                    cout << "Введите количество элементов: ";
                    cin >> N;
                    cout << "Введите элементы:\n";
                    auto start =
                        chrono::high_resolution_clock::now();
                    for (int i = 0; i < N; i++) {
                        int value;
                        cin >> value;
                        root = insert(root, value);
                    }
                    auto end =
                        chrono::high_resolution_clock::now();
                    cout << "\nAVL-дерево сформировано.\n";
                    cout << "Время формирования: "
                        << chrono::duration_cast
                        <chrono::microseconds>(end - start).count()
                        << " мкс\n";
                    cout << "\nНажмите Enter чтобы продолжить";
                    cin.ignore();
                    cin.get();
                    break;
                }
                case 0:
                    back = true;
                    break;
                default:
                    cout << "\nНеверный пункт меню\n";
                    cin.ignore();
                    cin.get();
                }
            }
            break;
        }
        case 2: {
            clear();
            if (root == nullptr) {
                cout << "Дерево пустое\n";
            }
            else {
                cout << "AVL-ДЕРЕВО:\n\n";
                printTree(root);
                ofstream file("AVL_tree.txt");
                if (file.is_open()) {
                    printTreeToFile(root, file);
                    file.close();
                }
                cout << "\nДерево сохранено в AVL_tree.txt\n";
            }
            cout << "\nНажмите Enter чтобы продолжить";
            cin.ignore();
            cin.get();
            break;
        }
        case 3: {
            bool back = false;
            while (!back) {
                clear();
                cout << "СКОРОСТЬ ОПЕРАЦИЙ\n\n";
                cout << "1. Вставка\n";
                cout << "2. Удаление\n";
                cout << "3. Поиск\n";
                cout << "0. Назад\n\n";
                cout << "Выбор: ";
                int opChoice;
                cin >> opChoice;
                switch (opChoice) {
                case 1: {
                    clear();
                    int value;
                    cout << "Введите элемент: ";
                    cin >> value;
                    auto start =
                        chrono::high_resolution_clock::now();
                    root = insert(root, value);
                    auto end =
                        chrono::high_resolution_clock::now();
                    cout << "\nЭлемент вставлен\n";
                    cout << "Время вставки: "
                        << chrono::duration_cast
                        <chrono::microseconds>(end - start).count()
                        << " мкс\n";
                    cout << "\nНажмите Enter чтобы продолжить";
                    cin.ignore();
                    cin.get();
                    break;
                }


                case 2: {
                    clear();
                    int value;
                    cout << "Введите элемент: ";
                    cin >> value;
                    auto start =
                        chrono::high_resolution_clock::now();
                    root = deleteNode(root, value);
                    auto end =
                        chrono::high_resolution_clock::now();
                    cout << "\nУдаление выполнено\n";
                    cout << "Время удаления: "
                        << chrono::duration_cast
                        <chrono::microseconds>(end - start).count()
                        << " мкс\n";
                    cout << "\nНажмите Enter чтобы продолжить";
                    cin.ignore();
                    cin.get();
                    break;
                }

                case 3: {
                    clear();
                    int value;
                    cout << "Введите элемент: ";
                    cin >> value;
                    auto start =
                        chrono::high_resolution_clock::now();
                    bool found = search(root, value);
                    auto end =
                        chrono::high_resolution_clock::now();
                    if (found) {
                        cout << "\nЭлемент найден\n";
                    }
                    else {
                        cout << "\nЭлемент не найден\n";
                    }
                    cout << "Время поиска: "
                        << chrono::duration_cast
                        <chrono::microseconds>(end - start).count()
                        << " мкс\n";
                    cout << "\nНажмите Enter чтобы продолжить";
                    cin.ignore();
                    cin.get();
                    break;
                }
                case 0:
                    back = true;
                    break;
                default:
                    cout << "\nНеверный пункт меню\n";
                    cin.ignore();
                    cin.get();
                }
            }
            break;
        }

        case 4: {

            clear();
            if (root == nullptr) {
                cout << "Дерево пустое\n";
            }
            else {
                auto start =
                    chrono::high_resolution_clock::now();
                int balance = getBalance(root);
                auto end =
                    chrono::high_resolution_clock::now();
                cout << "Баланс корня: "
                    << balance << "\n";
                cout << "Время проверки: "
                    << chrono::duration_cast
                    <chrono::microseconds>(end - start).count()
                    << " мкс\n";
            }

            cout << "\nНажмите Enter чтобы продолжить";
            cin.ignore();
            cin.get();
            break;
        }

        case 5: {
            clear();
            int variants;
            cout << "Введите количество вариантов: ";
            cin >> variants;
            ofstream taskFile("output_task.txt");
            ofstream keyFile("output_key.txt");
            ofstream ansFile("output_ans.txt");
            srand(time(0));
            for (int v = 1; v <= variants; v++) {
                taskFile << "========== Вариант "
                    << v
                    << " ==========\n";
                keyFile << "========== Вариант "
                    << v
                    << " ==========\n";
                ansFile << "========== Вариант "
                    << v
                    << " ==========\n";
                int arr[7];
                for (int i = 0; i < 7; i++) {

                    arr[i] = rand() % 101 - 50;
                }
                taskFile << "1. Построить AVL-дерево:\n";
                for (int i = 0; i < 7; i++) {

                    taskFile << arr[i] << " ";
                }
                taskFile << "\n";
                Node* tempRoot = nullptr;
                for (int i = 0; i < 7; i++) {

                    tempRoot = insert(tempRoot, arr[i]);
                }
                ansFile << "\nИсходное дерево:\n";
                printTreeToFile(tempRoot, ansFile);
                int insertValue = rand() % 101 - 50;
                taskFile << "\n2. Вставить элемент "
                    << insertValue << "\n";
                tempRoot = insert(tempRoot, insertValue);
                ansFile << "\nПосле вставки:\n";
                printTreeToFile(tempRoot, ansFile);
                int deleteValue = arr[3];
                taskFile << "\n3. Удалить элемент "
                    << deleteValue << "\n";
                tempRoot =
                    deleteNode(tempRoot, deleteValue);
                ansFile << "\nПосле удаления:\n";
                printTreeToFile(tempRoot, ansFile);
                keyFile << "Корень дерева: "
                    << tempRoot->key << "\n\n";
                freeTree(tempRoot);
            }
            taskFile.close();
            keyFile.close();
            ansFile.close();
            cout << "\nФайлы успешно созданы\n";
            cout << "\nНажмите Enter чтобы продолжить";
            cin.ignore();
            cin.get();
            break;
        }
        case 0: {
            exitProgram = true;
            break;
        }
        default: {
            cout << "\nНеверный пункт меню\n";
            cin.ignore();
            cin.get();
        }
        }
    }

    freeTree(root);
    return 0;
}