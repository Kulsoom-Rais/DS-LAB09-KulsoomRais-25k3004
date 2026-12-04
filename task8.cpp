
#include <iostream>
using namespace std;

int rotationCount = 0;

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
    rotationCount++;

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
    rotationCount++;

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

void displayBF(Node* root)
{
    if (root == NULL)
        return;

    displayBF(root->left);

    cout << root->data
         << " : " << balance(root) << endl;

    displayBF(root->right);
}

void displayTree(Node* root)
{
    cout << "\nRoot: ";

    if (root != NULL)
        cout << root->data;
    else
        cout << "Empty";

    cout << "\nHeight: " << height(root);

    cout << "\nBalance Factors:\n";
    displayBF(root);

    cout << "Total Rotations: "
         << rotationCount << endl;

    cout << "----------------------\n";
}

int main()
{
    Node* root = NULL;

    int initial[] =
    {
        50, 30, 70, 20, 40, 60,
        80, 10, 25, 35, 45
    };

    cout << "INITIAL CONSTRUCTION\n";

    for (int i = 0; i < 11; i++)
    {
        root = insert(root, initial[i]);

        cout << "\nInserted: " << initial[i];
        displayTree(root);
    }

    int insertValues[] = {5, 15, 22, 27};

    cout << "\nADDITIONAL INSERTIONS\n";

    for (int i = 0; i < 4; i++)
    {
        root = insert(root, insertValues[i]);

        cout << "\nInserted: " << insertValues[i];
        displayTree(root);
    }

    cout << "\nDELETE 80\n";

    root = deleteNode(root, 80);
    displayTree(root);

    int moreValues[] = {90, 100};

    cout << "\nMORE INSERTIONS\n";

    for (int i = 0; i < 2; i++)
    {
        root = insert(root, moreValues[i]);

        cout << "\nInserted: " << moreValues[i];
        displayTree(root);
    }

    int deleteValues[] = {70, 60};

    cout << "\nFINAL DELETIONS\n";

    for (int i = 0; i < 2; i++)
    {
        root = deleteNode(root, deleteValues[i]);

        cout << "\nDeleted: " << deleteValues[i];
        displayTree(root);
    }

    return 0;
}

