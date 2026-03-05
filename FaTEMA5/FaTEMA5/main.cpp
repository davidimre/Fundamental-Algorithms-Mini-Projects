/* Imre David - Andrei, group 30444
   L05-Hash Tables
*/

#include <iostream>
#include <stdio.h>
#include <string.h>

using namespace std;
#define table_size 10


typedef struct
{
    int id;
    char name[30];
} Entry;

typedef struct
{
    int key; 
    Entry data;
} HashEntry;

typedef struct
{
    HashEntry table[table_size];
} HashTable;

int insert(HashTable* hashTable, Entry entry)
{
    int key = entry.id;
    int index = key % table_size;
    int i = 1; 

    while (hashTable->table[index].key != -1) {
        index = (index + i * i) % table_size; 
        i++;
    }

    hashTable->table[index].key = key;
    hashTable->table[index].data = entry;

    return index;
}

int search(HashTable* hashTable, int key, Entry* result)
{
    int index = key % table_size;
    int i = 1; 

    while (hashTable->table[index].key != key)
    {
        if (hashTable->table[index].key == -1)
        {
            return -1; 
        }
        index = (index + i * i) % table_size; 
        i++;
    }

    *result = hashTable->table[index].data;

    return index; 
}

void demonstrate()
{
    HashTable hashTable;
    for (int i = 0; i < table_size; i++)
    {
        hashTable.table[i].key = -1; 
    }

    Entry entry1 = { 0,  "Mihai" };
    Entry entry2 = { 11, "Ion" };
    Entry entry3 = { 11, "Andrei" };
    Entry entry4 = { 21, "Marcel" };
    Entry entry5 = { 46, "George" };
    Entry entry6 = { 33, "Ioana" };
    Entry entry7 = { 14, "David" };

 
    insert(&hashTable, entry1);
    insert(&hashTable, entry2);
    insert(&hashTable, entry3);
    insert(&hashTable, entry4);
    insert(&hashTable, entry5);
    insert(&hashTable, entry6);
    insert(&hashTable, entry7);

    printf("Hash Table:\n");
    for (int i = 0; i < table_size; i++)
    {
        if (hashTable.table[i].key != -1)
        {
            printf("Index %d: ID = %d, Name = %s\n", i, hashTable.table[i].data.id, hashTable.table[i].data.name);
        }
        else
        {
            printf("Index %d: Empty\n", i);
        }
    }
    printf("\n");

    int searchKey =11;
    Entry result;
    int searchIndex = search(&hashTable, searchKey, &result);

    if (searchIndex != -1)
    {
        printf("Entry found at index %d: ID = %d, Name = %s\n", searchIndex, result.id, result.name);
    }
    else
    {
        printf("Entry with key %d not found.\n", searchKey);
    }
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
