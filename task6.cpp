
#include <iostream>
#include <queue>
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
    Node* newNode = new Node;

    newNode->data = value;
    newNode->height = 1;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

int getHeight(Node* root)
{
    if (root == NULL)
        return 0;

    return root->height;
}

int getBalance(Node* root)
{
    if (root == NULL)
        return 0;

    return getHeight(root->left) -
           getHeight(root->right);
}

int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

void updateHeight(Node* root)
{
    root->height = 1 + maxValue(
        getHeight(root->left),
        getHeight(root->right)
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

Node* insert(Node* root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);

    else if (value > root->data)
        root->right = insert(root->right, value);

    else
        return root;

    updateHeight(root);

    int bf = getBalance(root);

    if (bf > 1 && value < root->left->data)
    {
        cout << "LL Rotation at " << root->data << endl;
        return rightRotate(root);
    }

    if (bf < -1 && value > root->right->data)
    {
        cout << "RR Rotation at " << root->data << endl;
        return leftRotate(root);
    }

    if (bf > 1 && value > root->left->data)
    {
        cout << "LR Rotation at " << root->data << endl;

        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (bf < -1 && value < root->right->data)
    {
        cout << "RL Rotation at " << root->data << endl;

        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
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

    int bf = getBalance(root);

    if (bf > 1 && getBalance(root->left) >= 0)
    {
        cout << "LL Rebalancing at " << root->data << endl;
        return rightRotate(root);
    }

    if (bf > 1 && getBalance(root->left) < 0)
    {
        cout << "LR Rebalancing at " << root->data << endl;

        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (bf < -1 && getBalance(root->right) <= 0)
    {
        cout << "RR Rebalancing at " << root->data << endl;
        return leftRotate(root);
    }

    if (bf < -1 && getBalance(root->right) > 0)
    {
        cout << "RL Rebalancing at " << root->data << endl;

        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void displayBF(Node* root)
{
    if (root == NULL)
        return;

    displayBF(root->left);

    cout << "Node: " << root->data
         << "  BF: " << getBalance(root) << endl;

    displayBF(root->right);
}

void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

void levelOrder(Node* root)
{
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty())
    {
        Node* current = q.front();
        q.pop();

        cout << current->data << " ";

        if (current->left != NULL)
            q.push(current->left);

        if (current->right != NULL)
            q.push(current->right);
    }
}

int main()
{
    Node* root = NULL;

    int values[] =
    {
        45, 25, 65, 15, 35, 55,
        75, 10, 20, 30, 40, 5
    };

    cout << "AVL INSERTION\n";

    for (int i = 0; i < 12; i++)
    {
        cout << "\nInserting: " << values[i] << endl;

        root = insert(root, values[i]);

        cout << "Balance Factors:\n";
        displayBF(root);
    }

    int del[] = {75, 65, 55};

    cout << "\nAVL DELETION\n";

    for (int i = 0; i < 3; i++)
    {
        cout << "\nDeleting: " << del[i] << endl;

        root = deleteNode(root, del[i]);

        cout << "Balance Factors:\n";
        displayBF(root);
    }

    cout << "\nFinal Inorder: ";
    inorder(root);

    cout << "\nFinal Level Order: ";
    levelOrder(root);

    return 0;
}

