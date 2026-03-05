/* Imre David - Andrei, group 30444
   L08 - Disjoint sets -  MAKE_SET, UNION and FIND_SET
*/

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <queue>
#include <string>

using namespace std;

struct TNode
{
    int key;
    int rank;
    TNode* parent;
};

TNode* MAKE_SET(int key)
{
    
    TNode* node = (TNode*)malloc(sizeof(TNode));
    node->key = key;
    node->rank = 0;
    node->parent = node; 
    return node;
}

TNode* FIND_SET(TNode* x)
{
    TNode* node = x;
    TNode* node_compression = x;
    TNode* aux;

    while (node->parent != node)
    {
        node = node->parent;
    }

    while (node_compression->parent != node_compression)
    {
        aux = node_compression;
        node_compression->parent = node;
        node_compression = aux->parent;
    }

    return node;
}

void UNION(TNode* x, TNode* y)
{
    TNode* x1 = FIND_SET(x);
    TNode* y1 = FIND_SET(y);

    if (x1->rank > y1->rank)
    {
        y1->parent = x1;
    }
    else if (x1->rank < y1->rank)
    {
        x1->parent = y1;
    }
    else
    {
        y1->parent = x1;
        x1->rank++;
    }
}

void print_set(TNode* set[], int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << "Set " << set[i]->key << " root: " << FIND_SET(set[i])->key << endl;
    }
}

void demonstrate()
{
    
    TNode* set[10];
    for (int i = 0; i < 10; i++)
    {
        set[i] = MAKE_SET(i + 1); 
    }

    cout << "Initial sets:" << endl;
    print_set(set, 10);
    cout << endl;

    UNION(set[0], set[1]); // UNION(1, 2)
    cout << "After UNION(1, 2):" << endl;
    print_set(set, 10);
    cout << endl;

    UNION(set[1], set[2]); // UNION(2, 3)
    cout << "After UNION(2, 3):" << endl;
    print_set(set, 10);
    cout << endl;

    UNION(set[3], set[4]); // UNION(4, 5)
    cout << "After UNION(4, 5):" << endl;
    print_set(set, 10);
    cout << endl;

    UNION(set[2], set[4]); // UNION(3, 5)
    cout << "After UNION(3, 5):" << endl;
    print_set(set, 10);
    cout << endl;

    UNION(set[0], set[3]); // UNION(1, 4)
    cout << "After UNION(1, 4):" << endl;
    print_set(set, 10);
    cout << endl;

    
    cout << "FIND_SET(3): " << FIND_SET(set[2])->key << endl;
    cout << "FIND_SET(5): " << FIND_SET(set[4])->key << endl;
    cout << "FIND_SET(6): " << FIND_SET(set[5])->key << endl;
    cout << "FIND_SET(1): " << FIND_SET(set[0])->key << endl;
    cout << "FIND_SET(8): " << FIND_SET(set[7])->key << endl;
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

