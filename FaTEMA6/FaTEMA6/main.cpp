/* Imre David - Andrei, group 30444
   L06 - Multi-way Trees
*/

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <queue>
#include <string>

using namespace std;


typedef struct Node {
    int value;
    struct Node* left;
    struct Node* right;
    struct Node* parent;
} Node;

struct MultiwayNode {
    int value;
    vector<MultiwayNode*> children;
};

struct BinaryNode {
    int value;
    BinaryNode* leftChild;
    BinaryNode* rightSibling;

    BinaryNode(int val) : value(val), leftChild(nullptr), rightSibling(nullptr) {}
};

Node* createNode(int value) 
{
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->parent = NULL;
    return newNode;
}


Node* generateBalancedTree(int n) 
{
    if (n <= 0) 
    {
        return NULL;
    }

    Node** nodes = (Node**)malloc(n * sizeof(Node*));
    for (int i = 0; i < n; i++) 
    {
        nodes[i] = createNode(i + 1);
    }

    for (int i = 0; i < n; i++) 
    {
        int leftIdx = 2 * i + 1;
        int rightIdx = 2 * i + 2;
        if (leftIdx < n) 
        {
            nodes[i]->left = nodes[leftIdx];
            nodes[leftIdx]->parent = nodes[i];
        }
        if (rightIdx < n)
        {
            nodes[i]->right = nodes[rightIdx];
            nodes[rightIdx]->parent = nodes[i];
        }
    }

    Node* root = nodes[0];
    free(nodes);
    return root;
}


void recursiveTraversal(Node* node, int mode, int* result, int* index) 
{
    if (node == NULL) return;

    if (mode == 0)
        result[(*index)++] = node->value; 

    recursiveTraversal(node->left, mode, result, index);

    if (mode == 1)
        result[(*index)++] = node->value; 

    recursiveTraversal(node->right, mode, result, index);

    if (mode == 2)
        result[(*index)++] = node->value; 
}


void iterativeTraversal(Node* root, int* preorder, int* inorder, int* postorder, int n) 
{
    Node* node = root;
    int d = 1; 
    int preIndex = 0, inIndex = 0, postIndex = 0;

    while (!(node == root && d == 3 && postIndex == n)) 
    { 
        if (d == 1) 
        {
            preorder[preIndex++] = node->value;
            if (node->left) 
            {
                node = node->left;
            }
            else {
                d = 2;
            }
        }
        else if (d == 2)
        {
            inorder[inIndex++] = node->value;
            if (node->right) 
            {
                node = node->right;
                d = 1;
            }
            else {
                d = 3;
            }
        }
        else if (d == 3) 
        {
            postorder[postIndex++] = node->value;
            if (node->parent) 
            {
                if (node == node->parent->left) 
                {
                    d = 2;
                }
                node = node->parent;
            }
        }
    }
}

void printTraversal(const char* label, int* result, int size) 
{
    printf("%s: ", label);

    for (int i = 0; i < size; i++) 
    {
        printf("%d ", result[i]);
    }

    printf("\n");
}

void prettyPrintR1(vector<int>& parent) 
{
    cout << "R1: Parent Representation\n";

    for (int i = 1; i < parent.size(); i++) 
    {
        cout << i << " -> " << parent[i] << endl;
    }

    cout << endl;
}



void addChild(MultiwayNode* parent, MultiwayNode* child) 
{
    parent->children.push_back(child);
}

// t1
MultiwayNode* T1(vector<int>& parent) 
{
    int n = parent.size() - 1; 
    vector<MultiwayNode*> nodes(n + 1, nullptr);

    MultiwayNode* root = nullptr;

    for (int i = 1; i <= n; i++) 
    {
        nodes[i] = new MultiwayNode{ i };
    }

    for (int i = 1; i <= n; i++) 
    {
        if (parent[i] == -1) 
        {
            root = nodes[i]; 
        }
        else {
            addChild(nodes[parent[i]], nodes[i]);
        }
    }

    return root;
}

void prettyPrintR2(MultiwayNode* root, int depth = 0) 
{
    if (!root) return;

    for (int i = 0; i < depth; i++) 
        cout << "    ";

    cout << root->value;

    if (!root->children.empty()) 
    {
        cout << " -> ";
    }

    for (size_t i = 0; i < root->children.size(); i++) 
    {
        cout << root->children[i]->value;
        if (i != root->children.size() - 1) 
        {
            cout << " | "; 
        }
    }

    cout << endl;

    for (MultiwayNode* child : root->children) 
    {
        prettyPrintR2(child, depth + 1);
    }
}





// t2
BinaryNode* T2(MultiwayNode* root) 
{
    if (!root) return nullptr;

    BinaryNode* binaryRoot = new BinaryNode(root->value);

    if (!root->children.empty()) 
    {
        binaryRoot->leftChild = T2(root->children[0]);
        BinaryNode* sibling = binaryRoot->leftChild;

        for (size_t i = 1; i < root->children.size(); i++) 
        {
            sibling->rightSibling = T2(root->children[i]);
            sibling = sibling->rightSibling;
        }
    }

    return binaryRoot;
}

void prettyPrintR3(BinaryNode* root, int depth = 0) 
{
    if (!root) return;

    for (int i = 0; i < depth; i++)
        cout << "    ";

    cout << root->value;

    if (root->leftChild || root->rightSibling) {
        cout << " -> ";
    }

    if (root->leftChild) {
        cout << "LeftChild: " << root->leftChild->value;
    }

    if (root->rightSibling) {
        if (root->leftChild) cout << " | ";
        cout << "RightSibling: " << root->rightSibling->value;
    }

    cout << endl;

    prettyPrintR3(root->leftChild, depth + 1);     
    prettyPrintR3(root->rightSibling, depth);      
}



void demonstrate() 
{
    
    vector<int> parent = { 0, 2, 7, 5, 2, 7, 7, -1, 5, 2 }; 
    prettyPrintR1(parent);

    // t1
    MultiwayNode* rootR2 = T1(parent);
    cout << "R2: Multiway Tree Representation\n";
    prettyPrintR2(rootR2);

    // t2
    BinaryNode* rootR3 = T2(rootR2);
    cout << "\nR3: Binary Tree Representation\n";
    prettyPrintR3(rootR3);

   
    int n = 7; 
    Node* root = generateBalancedTree(n);
    int recPreorder[7], recInorder[7], recPostorder[7];
    int index = 0;

    recursiveTraversal(root, 0, recPreorder, &index);
    index = 0;
    recursiveTraversal(root, 1, recInorder, &index);
    index = 0;
    recursiveTraversal(root, 2, recPostorder, &index);
    
    int itPreorder[7], itInorder[7], itPostorder[7];
    iterativeTraversal(root, itPreorder, itInorder, itPostorder, n);

    printf("Recursive Traversals:\n");
    printTraversal("Preorder", recPreorder, n);
    printTraversal("Inorder", recInorder, n);
    printTraversal("Postorder", recPostorder, n);

    printf("\nIterative Traversals:\n");
    printTraversal("Preorder", itPreorder, n);
    printTraversal("Inorder", itInorder, n);
    printTraversal("Postorder", itPostorder, n);
}


/*TEST_CASE("Quick sort")
{
    // TODO: Write your unit tests here
    // Use REQUIRE( [condition] ); to perform checks
    // You can use the FillRandomArray to generate input data
    // and the IsSorted method to test the result of your sorting function.
    // For example:
    //   int data[100];
    //   FillRandomArray(data, 100);
    //   bubbleSort(data, 100);
    //   REQUIRE( IsSorted(data, 100) );
}
*/


int main()
{
    demonstrate();
}

/*
void benchmark(Profiler& profiler, AnalysisCase whichCase)
{
    // TODO: Write your benchmarks here, as explained in the readme
    // You should use profiler.startTimer/stopTimer for measuring and plotting measured time
}
*/
