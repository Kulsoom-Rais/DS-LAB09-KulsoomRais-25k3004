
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
    Node* n = new Node;

    n->data = value;
    n->left = NULL;
    n->right = NULL;

    return n;
}

// Normal BST insertion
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

// Calculate height
int height(Node* root)
{
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    if (leftHeight > rightHeight)
        return 1 + leftHeight;

    return 1 + rightHeight;
}

// Calculate balance factor
int balanceFactor(Node* root)
{
    if (root == NULL)
        return 0;

    return height(root->left) -
           height(root->right);
}

// Display balance factor of every node
void displayBF(Node* root)
{
    if (root == NULL)
        return;

    displayBF(root->left);

    cout << "Node: " << root->data
         << "  BF: " << balanceFactor(root)
         << endl;

    displayBF(root->right);
}

// Inorder traversal
void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);

    cout << root->data << " ";

    inorder(root->right);
}

// Count total nodes
int countNodes(Node* root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

// Convert BST into a right-sided vine
Node* createVine(Node* root)
{
    Node dummy;

    dummy.left = NULL;
    dummy.right = root;

    Node* tail = &dummy;
    Node* rest = tail->right;

    while (rest != NULL)
    {
        if (rest->left != NULL)
        {
            Node* temp = rest->left;

            rest->left = temp->right;
            temp->right = rest;

            rest = temp;
            tail->right = temp;
        }
        else
        {
            tail = rest;
            rest = rest->right;
        }
    }

    return dummy.right;
}

// Perform left rotations to compress the vine
void compress(Node* dummy, int count)
{
    Node* scanner = dummy;

    for (int i = 0; i < count; i++)
    {
        Node* child = scanner->right;

        if (child == NULL || child->right == NULL)
            break;

        Node* grandChild = child->right;

        scanner->right = grandChild;
        child->right = grandChild->left;
        grandChild->left = child;

        scanner = grandChild;
    }
}

// Convert existing BST into balanced BST
Node* convertToAVL(Node* root)
{
    Node dummy;

    dummy.left = NULL;
    dummy.right = createVine(root);

    int n = countNodes(dummy.right);

    // Find largest perfect tree size
    int m = 1;

    while (m <= n + 1)
        m = m * 2;

    m = m / 2 - 1;

    // First compression
    compress(&dummy, n - m);

    // Remaining compressions
    while (m > 1)
    {
        m = m / 2;

        compress(&dummy, m);
    }

    return dummy.right;
}

// Verify all balance factors
bool verifyAVL(Node* root)
{
    if (root == NULL)
        return true;

    int bf = balanceFactor(root);

    if (bf < -1 || bf > 1)
        return false;

    return verifyAVL(root->left) &&
           verifyAVL(root->right);
}

int main()
{
    Node* root = NULL;

    int values[] =
    {
        100, 90, 80, 70, 60,
        50, 40, 30, 20, 10
    };

    // Construct normal BST
    for (int i = 0; i < 10; i++)
        root = insert(root, values[i]);

    cout << "INITIAL BST\n";

    cout << "Inorder: ";
    inorder(root);

    cout << "\nHeight: " << height(root);

    cout << "\nBalance Factors:\n";
    displayBF(root);

    int originalCount = countNodes(root);

    // Convert existing BST using rotations
    root = convertToAVL(root);

    cout << "\n\nCONVERTED AVL TREE\n";

    cout << "Inorder: ";
    inorder(root);

    cout << "\nHeight: " << height(root);

    cout << "\nBalance Factors:\n";
    displayBF(root);

    // Verification
    cout << "\n\nVERIFICATION\n";

    if (verifyAVL(root))
        cout << "AVL Property: PASSED\n";
    else
        cout << "AVL Property: FAILED\n";

    if (originalCount == countNodes(root))
        cout << "All Original Nodes Preserved: YES\n";
    else
        cout << "All Original Nodes Preserved: NO\n";

    cout << "Original Node Count: "
         << originalCount << endl;

    cout << "Final Node Count: "
         << countNodes(root) << endl;

    return 0;
}

