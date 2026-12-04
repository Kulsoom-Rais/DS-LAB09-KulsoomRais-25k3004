
#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node* left;
    Node* right;
};

Node* createNode(int value)
{
    Node* newNode = new Node;
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Node* insert(Node* root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

Node* deleteOneChild(Node* root, int key)
{
    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteOneChild(root->left, key);

    else if (key > root->data)
        root->right = deleteOneChild(root->right, key);

    else
    {
        if (root->left != NULL && root->right == NULL)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        else if (root->right != NULL && root->left == NULL)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }
    }

    return root;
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

    int values[] = {50, 30, 70, 20, 40, 60};

    for (int i = 0; i < 6; i++)
        root = insert(root, values[i]);

    cout << "Before deletion: ";
    inorder(root);

    int key;

    cout << "\nEnter node with one child: ";
    cin >> key;

    root = deleteOneChild(root, key);

    cout << "\nAfter deletion: ";
    inorder(root);

    return 0;
}

