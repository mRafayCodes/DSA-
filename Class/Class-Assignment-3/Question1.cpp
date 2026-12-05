
#include <iostream>
#include <string>
using namespace std;

struct Node
{
    string data;
    Node* left;
    Node* right;
};

// Create Node
Node* createNode(string name)
{
    Node* newNode = new Node;

    newNode->data = name;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}


void deleteTree(Node* root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

bool checkInput(string pre[], string post[], int n)
{
    if (n <= 0 || n % 2 == 0)
        return false;

    for (int i = 0; i < n; i++)
    {
        int count = 0;

        for (int j = 0; j < n; j++)
        {
            if (pre[i] == post[j])
                count++;
        }

        if (count != 1)
            return false;
    }

    return true;
}

// Reconstruct Full Binary Tree
Node* reconstructTree(string pre[], string post[],
                      int preStart, int preEnd,
                      int postStart, int postEnd,
                      bool &valid)
{
    if (!valid)
        return NULL;

    
    if (pre[preStart] != post[postEnd])
    {
        valid = false;
        return NULL;
    }

   
    int total = preEnd - preStart + 1;

   
    if (total == 1)
    {
        return createNode(pre[preStart]);
    }

    if (total % 2 == 0)
    {
        valid = false;
        return NULL;
    }

    
    Node* root = createNode(pre[preStart]);


    string leftRoot = pre[preStart + 1];

    int position = -1;

    for (int i = postStart; i < postEnd; i++)
    {
        if (post[i] == leftRoot)
        {
            position = i;
            break;
        }
    }

    if (position == -1)
    {
        valid = false;
        deleteTree(root);
        return NULL;
    }


    int leftSize = position - postStart + 1;
    int rightSize = total - 1 - leftSize;

    if (leftSize <= 0 || rightSize <= 0 ||
        leftSize % 2 == 0 || rightSize % 2 == 0)
    {
        valid = false;
        deleteTree(root);
        return NULL;
    }

   
    root->left = reconstructTree(
        pre, post,
        preStart + 1,
        preStart + leftSize,
        postStart,
        position,
        valid
    );

  
    if (valid)
    {
        root->right = reconstructTree(
            pre, post,
            preStart + leftSize + 1,
            preEnd,
            position + 1,
            postEnd - 1,
            valid
        );
    }

    if (!valid)
    {
        deleteTree(root);
        return NULL;
    }

    return root;
}


void printHierarchy(Node* root, int level = 0)
{
    if (root == NULL)
        return;

    for (int i = 0; i < level; i++)
        cout << "    ";

    cout << root->data << endl;

    printHierarchy(root->left, level + 1);
    printHierarchy(root->right, level + 1);
}

// Preorder Traversal
void printPreorder(Node* root)
{
    if (root == NULL)
        return;

    cout << root->data << " ";

    printPreorder(root->left);
    printPreorder(root->right);
}

// Postorder Traversal
void printPostorder(Node* root)
{
    if (root == NULL)
        return;

    printPostorder(root->left);
    printPostorder(root->right);

    cout << root->data << " ";
}

// Run Test
void runTest(string pre[], string post[], int n)
{
    if (!checkInput(pre, post, n))
    {
        cout << "Invalid Input!" << endl;
        return;
    }

    bool valid = true;

    Node* root = reconstructTree(
        pre, post,
        0, n - 1,
        0, n - 1,
        valid
    );

    if (!valid || root == NULL)
    {
        cout << "Invalid Full Binary Tree!" << endl;
        deleteTree(root);
        return;
    }

    cout << "\nTree Hierarchy:\n";
    printHierarchy(root);

    cout << "\nPreorder: ";
    printPreorder(root);

    cout << "\nPostorder: ";
    printPostorder(root);

    cout << endl;

    deleteTree(root);
}

// Main Function
int main()
{
    // Test 1: Given TechTree
    string pre1[] = {
        "CEO", "Manager1", "TeamLead1",
        "Developer1", "Developer2",
        "TeamLead2", "Developer3", "Developer4",
        "Manager2", "TeamLead3",
        "Developer5", "Developer6",
        "TeamLead4", "Developer7", "Developer8"
    };

    string post1[] = {
        "Developer1", "Developer2", "TeamLead1",
        "Developer3", "Developer4", "TeamLead2",
        "Manager1", "Developer5", "Developer6",
        "TeamLead3", "Developer7", "Developer8",
        "TeamLead4", "Manager2", "CEO"
    };

    cout << "TEST 1: TechTree\n";
    runTest(pre1, post1, 15);

    // Test 2: Single Node
    string pre2[] = {"CEO"};
    string post2[] = {"CEO"};

    cout << "\nTEST 2: Single Node\n";
    runTest(pre2, post2, 1);

    // Test 3: Invalid Input
    string pre3[] = {"A", "B", "C"};
    string post3[] = {"B", "A", "C"};

    cout << "\nTEST 3: Invalid Input\n";
    runTest(pre3, post3, 3);

    return 0;
}
