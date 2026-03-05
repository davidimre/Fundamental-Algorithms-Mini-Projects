/* Imre David - Andrei, group 30444
   L07 - Dynamic Order Statistics - Build tree
*/

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <queue>
#include <string>

using namespace std;


typedef struct Node
{
    int key;
    int size; 
    struct Node* left;
    struct Node* right;
} Node;


Node* newNode(int key)
{
    Node* node = (Node*)malloc(sizeof(Node));
    node->key = key;
    node->size = 1;
    node->left = node->right = NULL;
    return node;
}


int getSize(Node* node)
{
    if (node != NULL) 
    {
        return node->size;
    }
    else {
        return 0;
    }
}



void updateSize(Node* node)
{
    if (node != NULL)
    {
        node->size = 1 + getSize(node->left) + getSize(node->right);
    }
}


Node* leftRotate(Node* x)
{
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateSize(x);
    updateSize(y);
    return y;
}


Node* rightRotate(Node* y)
{
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateSize(y);
    updateSize(x);
    return x;
}


Node* buildTree(int n)
{
    if (n <= 0) 
        return NULL;

    int mid = n / 2;
    Node* root = newNode(mid + 1);

    root->left = buildTree(mid);
    root->right = buildTree(n - mid - 1);

    updateSize(root);

    return root;
}

void printTree(Node* root, int space)
{
    if (root == NULL) 
        return;

    space += 5;

    printTree(root->right, space);

    printf("\n");
    for (int i = 5; i < space; i++)
    {
        printf(" ");
    }
    printf("%d\n", root->key);

    printTree(root->left, space);
}


void demonstrate()
{
    int n = 11;
    Node* root = buildTree(n);

    printf("Tree (n=%d):\n", n);
    printTree(root, 0);

    free(root);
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

