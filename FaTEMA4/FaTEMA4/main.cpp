/* Imre David - Andrei, group 30444
   L04- Merge k Ordered Lists
*/

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <vector>

using namespace std;

typedef struct Record {
    int key;
} Record;

typedef struct TNode {
    Record data;
    struct TNode* next;
} Node;

typedef struct List {
    Node* head;
    Node* tail;
} List;

struct HeapNode {
    int value;       
    Node* node;    
};


void appendToList(List* list, int key, int listIndex) 
{
    Node* newNode = new Node;
    newNode->data.key = key;
    newNode->next = NULL;
    if (list->head == NULL) 
    {
        list->head = list->tail = newNode;
    }
    else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
}

void generateKSortedLists(List* lists[], int k, int n) 
{
    srand(time(0));
    int remaining = n;

    for (int i = 0; i < k; ++i) 
    {
        lists[i] = new List{ NULL, NULL };

        int listSize;

        if (i == k - 1) 
        {
            listSize = remaining;
        }
        else 
        {
            listSize = rand() % (remaining / (k - i)) + 1;
        }
        remaining -= listSize;

        int lastValue = rand() % 10;
        for (int j = 0; j < listSize; ++j) 
        {
            lastValue += rand() % 10; 
            appendToList(lists[i], lastValue, i);
        }
    }
}

void mergeKOrderedLists(List* lists[], int k, int n) 
{
    Node* merged_head = NULL;
    Node* merged_tail = NULL;

    while (1) 
    {
        int smallest = -1;
        int min_value = INT_MAX;
        for (int i = 0; i < k; ++i) 
        {
            if (lists[i]->head != NULL && lists[i]->head->data.key < min_value) 
            {
                min_value = lists[i]->head->data.key;
                smallest = i;
            }
        }
        if (smallest == -1)
        {
            break;
        }
        Node* new_node = new Node;
        new_node->data = lists[smallest]->head->data;
        new_node->next = NULL;

        if (merged_head == NULL)
        {
            merged_head = new_node;
        }
        else {
            merged_tail->next = new_node;
        }
        merged_tail = new_node;
        lists[smallest]->head = lists[smallest]->head->next;
    }

    printf("Merged List (Direct Merge): ");
    Node* current = merged_head;
    while (current != NULL) 
    {
        printf("%d ", current->data.key);
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    printf("\n");
}

void minHeapify(HeapNode heap[], int n, int i) 
{
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && heap[left].value < heap[smallest].value) 
    {
        smallest = left;
    }

    if (right < n && heap[right].value < heap[smallest].value) 
    {
        smallest = right;
    }

    if (smallest != i)
    {
        std::swap(heap[i], heap[smallest]);
        minHeapify(heap, n, smallest);
    }
}

void buildMinHeap(HeapNode heap[], int n) 
{
    for (int i = (n / 2) - 1; i >= 0; --i) 
    {
        minHeapify(heap, n, i);
    }
}

void mergeKListsUsingMinHeap(List* lists[], int k) 
{
    std::vector<HeapNode> heap;

    for (int i = 0; i < k; ++i) 
    {
        if (lists[i]->head != nullptr) 
        {
            heap.push_back({ lists[i]->head->data.key, lists[i]->head });
        }
    }

    buildMinHeap(heap.data(), heap.size());

    Node* mergedHead = new Node();
    Node* mergedTail = mergedHead;

    while (!heap.empty()) 
    {
        HeapNode minNode = heap[0];
        mergedTail->next = new Node{ minNode.node->data, nullptr };
        mergedTail = mergedTail->next;

        if (minNode.node->next != nullptr) 
        {
            heap[0] = { minNode.node->next->data.key, minNode.node->next };
        }
        else {
            heap.erase(heap.begin());
        }

        if (!heap.empty()) 
        {
            buildMinHeap(heap.data(), heap.size());
        }
    }

    Node* result = mergedHead->next;
    delete mergedHead;  

    printf("Merged List (Min-Heap): ");
    Node* current = result;
    while (current != NULL)
    {
        printf("%d ", current->data.key);
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    printf("\n");
}

void printLists(List* lists[], int k) 
{
    for (int i = 0; i < k; ++i) 
    {
        printf("List %d: ", i);
        Node* current = lists[i]->head;
        while (current != NULL)
        {
            printf("%d ", current->data.key);
            current = current->next;
        }
        printf("\n");
    }
}

void demonstrate() 
{
    const int k = 4;
    int n = 20;
    List* lists[k];

    generateKSortedLists(lists, k, n);
    printf("Generated Sorted Lists:\n");
    printLists(lists, k);

    printf("\nMerging using Direct Merge:\n");
    mergeKOrderedLists(lists, k, n);

    generateKSortedLists(lists, k, n);
    printf("\nGenerated Sorted Lists:\n");
    printLists(lists, k);

    printf("\nMerging using Min-Heap:\n");
    mergeKListsUsingMinHeap(lists, k);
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
