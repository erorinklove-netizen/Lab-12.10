#include <iostream>
#include <iomanip>
#include <vector>
#include <limits> // Потрібно для очищення буфера

using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

// --- Subprograms ---

Node* insertNode(Node* root, int value) {
    if (root == nullptr) return new Node(value);
    if (value < root->data) root->left = insertNode(root->left, value);
    else if (value > root->data) root->right = insertNode(root->right, value);
    return root;
}

Node* findNode(Node* root, int value) {
    if (root == nullptr || root->data == value) return root;
    if (value < root->data) return findNode(root->left, value);
    return findNode(root->right, value);
}

Node* findMin(Node* node) {
    Node* current = node;
    while (current && current->left != nullptr) current = current->left;
    return current;
}

Node* deleteNode(Node* root, int value) {
    if (root == nullptr) return root;
    if (value < root->data) root->left = deleteNode(root->left, value);
    else if (value > root->data) root->right = deleteNode(root->right, value);
    else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }
    return root;
}

void displayTree(Node* root, int indent = 0) {
    if (root != nullptr) {
        if (root->right) displayTree(root->right, indent + 8);
        if (indent) cout << setw(indent) << " ";
        cout << root->data << "\n";
        if (root->left) displayTree(root->left, indent + 8);
    }
}

void processLevelN(Node* root, int targetLevel, int currentLevel, int& count, vector<int>& values) {
    if (root == nullptr) return;
    if (currentLevel == targetLevel) {
        count++;
        values.push_back(root->data);
        return;
    }
    processLevelN(root->left, targetLevel, currentLevel + 1, count, values);
    processLevelN(root->right, targetLevel, currentLevel + 1, count, values);
}

void clearMemory(Node* root) {
    if (root == nullptr) return;
    clearMemory(root->left);
    clearMemory(root->right);
    delete root;
}

// Функція для безпечного зчитування цілих чисел
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int main() {
    Node* root = nullptr;
    int choice;

    while (true) {
        cout << "\n===== BINARY TREE MENU =====\n";
        cout << "1. Add Node(s)\n";
        cout << "2. Delete Node\n";
        cout << "3. Search for Node\n";
        cout << "4. Display Tree Structure\n";
        cout << "5. Process Level N (Variant 7)\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            clearInput();
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: {
            cout << "Enter values (separate by space, end with any non-digit): ";
            int val;
            while (cin >> val) {
                root = insertNode(root, val);
            }
            clearInput(); // Очищуємо "нон-діжит" після завершення введення
            break;
        }
        case 2: {
            int val;
            cout << "Enter value to delete: ";
            if (cin >> val) root = deleteNode(root, val);
            else clearInput();
            break;
        }
        case 3: {
            int val;
            cout << "Enter value to find: ";
            if (cin >> val) {
                cout << (findNode(root, val) ? "Result: Found." : "Result: NOT found.") << endl;
            }
            else clearInput();
            break;
        }
        case 4:
            cout << "\n--- Tree Structure (sideways) ---\n";
            if (root == nullptr) cout << "Tree is empty.\n";
            else displayTree(root);
            break;
        case 5: {
            int n;
            cout << "Enter level N (root is 0): ";
            if (cin >> n) {
                int count = 0;
                vector<int> vals;
                processLevelN(root, n, 0, count, vals);
                cout << "Nodes at level " << n << ": " << count << "\nValues: ";
                for (int v : vals) cout << v << " ";
                cout << endl;
            }
            else clearInput();
            break;
        }
        default:
            cout << "Unknown choice.\n";
        }
    }

    clearMemory(root);
    return 0;
}