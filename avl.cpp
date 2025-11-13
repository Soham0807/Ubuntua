#include <iostream>
#include <string>
using namespace std;

struct Node {
    string key;
    string value;
    Node *left, *right;
    int height;
    Node(string k, string v) {
        key = k;
        value = v;
        left = right = nullptr;
        height = 1;
    }
};

class AVLDictionary {
    Node* root;

public:
    AVLDictionary() { root = nullptr; }

    int height(Node* n) {
        return n ? n->height : 0;
    }

    int getBalance(Node* n) {
        return n ? height(n->left) - height(n->right) : 0;
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }

    Node* insert(Node* node, string key, string value) {
        if (!node) return new Node(key, value);

        if (key < node->key)
            node->left = insert(node->left, key, value);
        else if (key > node->key)
            node->right = insert(node->right, key, value);
        else {
            cout << "Duplicate key not allowed!\n";
            return node;
        }

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        // Balancing
        if (balance > 1 && key < node->left->key) return rightRotate(node); // LL
        if (balance < -1 && key > node->right->key) return leftRotate(node); // RR
        if (balance > 1 && key > node->left->key) { // LR
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && key < node->right->key) { // RL
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Node* minValueNode(Node* node) {
        Node* current = node;
        while (current->left != nullptr)
            current = current->left;
        return current;
    }

    Node* deleteNode(Node* root, string key) {
        if (!root) return root;

        if (key < root->key)
            root->left = deleteNode(root->left, key);
        else if (key > root->key)
            root->right = deleteNode(root->right, key);
        else {
            if ((root->left == nullptr) || (root->right == nullptr)) {
                Node* temp = root->left ? root->left : root->right;
                if (temp == nullptr) {
                    temp = root;
                    root = nullptr;
                } else
                    *root = *temp;
                delete temp;
            } else {
                Node* temp = minValueNode(root->right);
                root->key = temp->key;
                root->value = temp->value;
                root->right = deleteNode(root->right, temp->key);
            }
        }

        if (!root) return root;

        root->height = 1 + max(height(root->left), height(root->right));
        int balance = getBalance(root);

        // Balancing
        if (balance > 1 && getBalance(root->left) >= 0) return rightRotate(root);
        if (balance > 1 && getBalance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }
        if (balance < -1 && getBalance(root->right) <= 0) return leftRotate(root);
        if (balance < -1 && getBalance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    Node* search(Node* root, string key, int &comparisons) {
        if (!root) return nullptr;
        comparisons++;
        if (key == root->key)
            return root;
        else if (key < root->key)
            return search(root->left, key, comparisons);
        else
            return search(root->right, key, comparisons);
    }

    void inorder(Node* root) {
        if (root) {
            inorder(root->left);
            cout << root->key << " : " << root->value << endl;
            inorder(root->right);
        }
    }

    void reverseInorder(Node* root) {
        if (root) {
            reverseInorder(root->right);
            cout << root->key << " : " << root->value << endl;
            reverseInorder(root->left);
        }
    }

    // Wrappers for menu
    void insertKey() {
        string k, v;
        cout << "Enter key: ";
        cin >> k;
        cout << "Enter value: ";
        cin >> v;
        root = insert(root, k, v);
    }

    void deleteKey() {
        string k;
        cout << "Enter key to delete: ";
        cin >> k;
        root = deleteNode(root, k);
    }

    void searchKey() {
        string k;
        cout << "Enter key to find: ";
        cin >> k;
        int comps = 0;
        Node* result = search(root, k, comps);
        if (result)
            cout << "Found: " << result->key << " → " << result->value << endl;
        else
            cout << "Key not found!\n";
        cout << "Comparisons made: " << comps << endl;
    }

    void displayAsc() {
        cout << "\nDictionary in Ascending order:\n";
        inorder(root);
    }

    void displayDesc() {
        cout << "\nDictionary in Descending order:\n";
        reverseInorder(root);
    }
};

int main() {
    AVLDictionary dict;
    int choice;

    do {
        cout << "\n--- AVL Dictionary Menu ---\n";
        cout << "1. Insert (key, value)\n";
        cout << "2. Delete key\n";
        cout << "3. Find key\n";
        cout << "4. Display Ascending order\n";
        cout << "5. Display Descending order\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: dict.insertKey(); break;
            case 2: dict.deleteKey(); break;
            case 3: dict.searchKey(); break;
            case 4: dict.displayAsc(); break;
            case 5: dict.displayDesc(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}
