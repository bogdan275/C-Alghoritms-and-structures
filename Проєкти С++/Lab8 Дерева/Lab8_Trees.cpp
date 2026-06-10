#include <iostream>
#include <queue>

using namespace std;

struct Tree {
    int value;
    Tree* left;
    Tree* right;

    Tree(int data) {
		value = data;
		left = nullptr;
		right = nullptr;
    }
};

int countOfNodes(Tree* tree) {
    if (tree == nullptr) {
        return 0;
    }

    return 1 + countOfNodes(tree->left) + countOfNodes(tree->right);
}

string findElement(Tree* tree, int element) {
    if (tree == nullptr) {
        return "Element not found";
    }
    if (tree->value == element) {
        return "Element found";
    }
    string leftSearch = findElement(tree->left, element);
    if (leftSearch == "Element found") {
        return leftSearch;
    }
	return findElement(tree->right, element);
}

// ----------------------------------------Обходи-------------------------------------------

void inorder(Tree* root)
{
    if (root == nullptr) {
        return;
    }

    inorder(root->left);

    cout << root->value << " ";

    inorder(root->right);
}



void preorder(Tree* root)
{
    if (root == nullptr) {
        return;
    }
    cout << root->value << " ";

    preorder(root->left);

    preorder(root->right);
}


void postorder(Tree* root)
{
    if (root == nullptr) {
        return;
    }

    postorder(root->left);

    postorder(root->right);

    cout << root->value << " ";
}


// ----------------------------------------Властивості та характеристики-------------------------------------------

int height(Tree* root) {
    if (root == nullptr) {
        return -1;
    }

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return max(leftHeight, rightHeight) + 1;
}


int findMax(Tree* root) {
    if (root == nullptr) {
        return INT_MIN;
    }

    int leftMax = findMax(root->left);
    int rightMax = findMax(root->right);

    return max({ root->value, leftMax, rightMax });
}


int findMin(Tree* root) {
    if (root == nullptr) {
        return INT_MAX;
    }

    int leftMax = findMin(root->left);
    int rightMax = findMin(root->right);

    return min({ root->value, leftMax, rightMax });
}


int countLeaves(Tree* root) {
    if (root == nullptr) {
        return 0;
    }

    if (root->left == nullptr && root->right == nullptr) {
        return 1;
    }

    return countLeaves(root->left) + countLeaves(root->right);
}


// ----------------------------------------Обхід дерева в ширину-------------------------------------------

void levelOrderTraversal(Tree* root) {
    if (root == nullptr) {
        return;
    }
    queue<Tree*> elements;
    elements.push(root);

    while (!elements.empty()) {
        Tree* current = elements.front();
        elements.pop();
        cout << current->value << " ";

        if (current->left != nullptr) {
            elements.push(current->left);
        }
        if (current->right != nullptr) {
            elements.push(current->right);
        }
    }
}




int main()
{
    Tree* mytree = new Tree(1);
    mytree->left = new Tree(2);
    mytree->right = new Tree(3);
    mytree->left->left = new Tree(4);
    mytree->left->right = new Tree(5);

	cout << "Number of nodes in the tree: " << countOfNodes(mytree)  << endl;
	cout << "Search for 5: " << findElement(mytree, 5) << endl;
    cout << "Search for 10" << findElement(mytree, 10) << endl;

    cout << "Inorder: ";
    inorder(mytree);
    cout << "\n";

    cout << "Preorder: ";
    preorder(mytree);
    cout << "\n";

    cout << "Postorder: ";
    postorder(mytree);
    cout << "\n";

    cout << "Height: " << height(mytree) << "\n";
    cout << "Max value: " << findMax(mytree) << "\n";
    cout << "Min value: " << findMin(mytree) << "\n";
    cout << "Number of leaves: " << countLeaves(mytree) << "\n";

    cout << "Level Order Traversal:";
    levelOrderTraversal(mytree);
    cout << "\n";



	return 0;


}
