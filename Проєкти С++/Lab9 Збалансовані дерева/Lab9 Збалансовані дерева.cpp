#include <iostream>
#include <cmath>
using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    Node* root;

    // Отримати висоту вузла
    int get_height(Node* node) {
        if (node == nullptr)
            return 0;
		return node->height;
    }

    // Обчислити баланс-фактор вузла
    int get_balance(Node* node) {
        if (node == nullptr)
            return 0;
		return get_height(node->left) - get_height(node->right);
    }

    // Праве обертання
    Node* rotate_right(Node* y) {

        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(get_height(y->left), get_height(y->right)) + 1;
        x->height = max(get_height(x->left), get_height(x->right)) + 1;

        return x;  

    }

    // Ліве обертання
    Node* rotate_left(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        // Виконуємо обертання
        y->left = x;
        x->right = T2;

        // Оновлюємо висоти
        x->height = max(get_height(x->left), get_height(x->right)) + 1;
        y->height = max(get_height(y->left), get_height(y->right)) + 1;

        return y;  // Новий корінь

    }

    // Вставка з балансуванням
    Node* insert_helper(Node* node, int data) {
        if (node == nullptr) {
            return new Node(data);
        }

        if (data < node->key) {
            node->left = insert_helper(node->left, data);
        }
        else if (data > node->key) {
            node->right = insert_helper(node->right, data);
        }
        else {
            return node;
        }

        node->height = 1 + max(get_height(node->left),
            get_height(node->right));

        int balance = get_balance(node);

        // LL випадок
        if (balance > 1 && data < node->left->key) {
            return rotate_right(node);
        }

        // RR випадок
        if (balance < -1 && data > node->right->key) {
            return rotate_left(node);
        }

        // LR випадок
        if (balance > 1 && data > node->left->key) {
            node->left = rotate_left(node->left);
            return rotate_right(node);
        }

        // RL випадок
        if (balance < -1 && data < node->right->key) {
            node->right = rotate_right(node->right);
            return rotate_left(node);
        }

        return node;

    }

    // Перевірка збалансованості
    bool is_balanced_helper(Node* node, int& height) {
        if (node == nullptr) {
            height = 0;
            return true;
        }
        int left_height = 0;
        int right_height = 0;

        bool left_balanced = is_balanced_helper(node->left, left_height);
        bool right_balanced = is_balanced_helper(node->right, right_height);
        
        height = max(left_height, right_height) + 1;
        if (abs(left_height - right_height) > 1)
            return false;
		return left_balanced && right_balanced;
    }

    // Вивід дерева
	// indent це відступ для візуалізації
	// last вказує, чи є цей вузол останнім дочірнім вузлом
    void print_helper(Node* node, string indent, bool last) {
        if (node != nullptr) {
            cout << indent;
            if (last) {
                cout << "R|---";
                indent += "     ";
            }
            else {
                cout << "L|---";
                indent += "|    ";
            }
            cout << node->key << endl;
            print_helper(node->left, indent, false);
            print_helper(node->right, indent, true);
		}
    }

public:
    AVLTree() : root(nullptr) {}

    void insert(int key) {
        root = insert_helper(root, key);
    }

    bool is_balanced() {
        int height = 0;
        return is_balanced_helper(root, height);
    }

    int height() {
        return get_height(root);
    }

    void print_tree() {
		print_helper(root, "", true);
    }
};

int main() {
    AVLTree tree;

    cout << "=== ВСТАВКА ЕЛЕМЕНТІВ ===" << endl;
    int values[] = { 10, 20, 30, 40, 50, 25 };

    for (int val : values) {
        tree.insert(val);
        cout << "Вставлено: " << val << endl;
        cout << "Висота дерева: " << tree.height() << endl;
        cout << "Збалансоване: " << (tree.is_balanced() ? "Так" : "Ні") << endl;
        cout << endl;
    }

    cout << "=== СТРУКТУРА ДЕРЕВА ===" << endl;
    tree.print_tree();

    cout << "\n=== ФІНАЛЬНА ПЕРЕВІРКА ===" << endl;
    cout << "Загальна висота: " << tree.height() << endl;
    cout << "Дерево збалансоване: " << (tree.is_balanced() ? "Так" : "Ні") << endl;

    return 0;
}