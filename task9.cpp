
#include <iostream>
#include <vector>
using namespace std;

struct Node
{
    int data;
    int height;
    Node* left;
    Node* right;
};

Node* createNode(int value)
{
    Node* n = new Node;

    n->data = value;
    n->height = 1;
    n->left = NULL;
    n->right = NULL;

    return n;
}

int height(Node* root)
{
    if (root == NULL)
        return 0;

    return root->height;
}

int balance(Node* root)
{
    if (root == NULL)
        return 0;

    return height(root->left) - height(root->right);
}

int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

void updateHeight(Node* root)
{
    root->height = 1 + maxValue(
        height(root->left),
        height(root->right)
    );
}

Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    updateHeight(y);
    updateHeight(x);

    return x;
}

Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    updateHeight(x);
    updateHeight(y);

    return y;
}

Node* insert(Node* root, int key)
{
    if (root == NULL)
        return createNode(key);

    if (key < root->data)
        root->left = insert(root->left, key);

    else if (key > root->data)
        root->right = insert(root->right, key);

    else
        return root;

    updateHeight(root);

    int bf = balance(root);

    if (bf > 1 && key < root->left->data)
        return rightRotate(root);

    if (bf < -1 && key > root->right->data)
        return leftRotate(root);

    if (bf > 1 && key > root->left->data)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (bf < -1 && key < root->right->data)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

Node* search(Node* root, int key)
{
    if (root == NULL)
        return NULL;

    if (root->data == key)
        return root;

    if (key < root->data)
        return search(root->left, key);

    return search(root->right, key);
}

Node* findMin(Node* root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int key)
{
    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteNode(root->left, key);

    else if (key > root->data)
        root->right = deleteNode(root->right, key);

    else
    {
        if (root->left == NULL || root->right == NULL)
        {
            Node* temp;

            if (root->left != NULL)
                temp = root->left;
            else
                temp = root->right;

            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->data = temp->data;

        root->right = deleteNode(root->right, temp->data);
    }

    updateHeight(root);

    int bf = balance(root);

    if (bf > 1 && balance(root->left) >= 0)
        return rightRotate(root);

    if (bf > 1 && balance(root->left) < 0)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (bf < -1 && balance(root->right) <= 0)
        return leftRotate(root);

    if (bf < -1 && balance(root->right) > 0)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Collect all leaf nodes without modifying the tree
void getLeaves(Node* root, vector<int>& leaves)
{
    if (root == NULL)
        return;

    if (root->left == NULL && root->right == NULL)
    {
        leaves.push_back(root->data);
        return;
    }

    getLeaves(root->left, leaves);
    getLeaves(root->right, leaves);
}

void deleteLargeLeaves(Node*& root)
{
    while (true)
    {
        vector<int> leaves;

        getLeaves(root, leaves);

        int key = -1;

        // Find the smallest leaf greater than 60
        for (int i = 0; i < (int)leaves.size(); i++)
        {
            if (leaves[i] > 60)
            {
                if (key == -1 || leaves[i] < key)
                    key = leaves[i];
            }
        }

        if (key == -1)
            break;

        cout << "Deleting leaf: " << key << endl;

        root = deleteNode(root, key);
    }
}

// Return leaf values in ascending order
void displayLeaves(Node* root)
{
    vector<int> leaves;

    getLeaves(root, leaves);

    // Sort the leaf values
    for (int i = 0; i < (int)leaves.size(); i++)
    {
        for (int j = i + 1; j < (int)leaves.size(); j++)
        {
            if (leaves[i] > leaves[j])
            {
                int temp = leaves[i];
                leaves[i] = leaves[j];
                leaves[j] = temp;
            }
        }
    }

    cout << "Leaf nodes in ascending order: ";

    for (int i = 0; i < (int)leaves.size(); i++)
        cout << leaves[i] << " ";
}

void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main()
{
    Node* root = NULL;

    int values[] =
    {
        40, 20, 60, 10, 30,
        50, 70, 25, 35
    };

    for (int i = 0; i < 9; i++)
        root = insert(root, values[i]);

    int keys[] = {25, 55, 70};

    cout << "SEARCH RESULTS\n";

    for (int i = 0; i < 3; i++)
    {
        if (search(root, keys[i]) != NULL)
            cout << keys[i] << " Found\n";
        else
            cout << keys[i] << " Not Found\n";
    }

    // Delete the root
    cout << "\nDeleting root: " << root->data << endl;

    int rootValue = root->data;

    root = deleteNode(root, rootValue);

    int more[] = {15, 5, 65, 75, 80};

    cout << "\nINSERTING NEW VALUES\n";

    for (int i = 0; i < 5; i++)
        root = insert(root, more[i]);

    cout << "\nDELETING LEAVES GREATER THAN 60\n";

    deleteLargeLeaves(root);

    cout << "\nFinal Inorder: ";
    inorder(root);

    cout << "\nFinal Tree Height: "
         << height(root);

    cout << endl;

    displayLeaves(root);

    return 0;
}

