/* Imre David - Andrei, group 30444
   L01-Direct Sorting Methods
*/


#include "Profiler.h"
#include <iostream>

using namespace std;

Profiler profiler("direct sorting");

#define ARRAY_MAX_SIZE 10000
#define MAX_SIZE 3000
#define STEP_SIZE 100

void bubbleSort(int a[ARRAY_MAX_SIZE], int n)
    {

        int i, j;
        bool sorted = false;

        Operation opbubble_assig = profiler.createOperation("bubble_assig", n);
        Operation opbubble_comp = profiler.createOperation("bubble_comp", n);
        

        for (i = 0; i < n - 1; i++)
        {
            for (j = i + 1; j < n; j++)
            {
                opbubble_comp.count();
                if (a[i] > a[j])
                {
                    opbubble_assig.count(3);
                    swap(a[i], a[j]);
                    sorted = true;
                }
            }
            opbubble_comp.count();
            if (sorted == false)
                break;
        }

    }

void selectionSort(int a[ARRAY_MAX_SIZE], int n)
    {
        Operation opselection_assig = profiler.createOperation("selection_assig", n);
        Operation opselection_comp = profiler.createOperation("selection_comp", n);

        int i, j, current_min;
        for (i = 0; i < n - 1; i++)
        {
            current_min = i;
            for (j = i + 1; j < n; j++)
            {
                opselection_comp.count();
                if (a[j] < a[current_min])
                    current_min = j;
            }
            if (current_min != i)
            {
                swap(a[current_min], a[i]);
                opselection_assig.count(3);
            }
        }

    }

void insertionSort(int a[ARRAY_MAX_SIZE], int n)
    {


        Operation opinsertion_assig = profiler.createOperation("insertion_assig", n);
        Operation opinsertion_comp = profiler.createOperation("insertion_comp", n);

        int i, j, key;

        for (j = 1; j < n; j++)
        {
            key = a[j];
            opinsertion_assig.count();
            i = j - 1;
            while (i >= 0 && a[i] > key)
            {
                opinsertion_comp.count();
                a[i + 1] = a[i];
                opinsertion_assig.count();
                i = i - 1;
            }
            a[i + 1] = key;
            if (i + 1 != j)
            {
                opinsertion_comp.count();
            }
               
        }
    }

void binaryInsertionSort(int* values, int n, Operation* opAsg, Operation* opCmp)
    {
        // TODO: Binary Insertion sort implementation here
    }

void demonstrate()
    {
        int a[6] = { 2,1,4,6,3,11 };
        int n = sizeof(a) / sizeof(a[0]);

        insertionSort(a, n);
        std::cout << "Demo insertion:";
        for (int i = 0; i < n; i++)
        {
            std::cout << a[i];
        }

        cout << "\n";

        bubbleSort(a, n);
        std::cout << "Demo bubble:";
        for (int i = 0; i < n; i++)
        {
            std::cout << a[i];
        }

        cout << "\n";

        selectionSort(a, n);
        std::cout << "Demo selection:";
        for (int i = 0; i < n; i++)
        {
            std::cout << a[i];
        }

        cout << "\n";

    }

/*TEST_CASE("Direct sorting methods")
    {
        // TODO: Write your unit tests here
        // Use REQUIRE( [condition] ); to perform checks
        // You can use the FillRandomArray to generate input data
        // and the IsSorted method to test the result of your sorting function.
        // For example:
        //int data[100];
        //FillRandomArray(data, 100);
        //bubbleSort(data, 100);
        //REQUIRE(IsSorted(data, 100));
    }
*/


void copyArray(int a[ARRAY_MAX_SIZE], int b[ARRAY_MAX_SIZE], int n)
    {
        for (int i = 0; i < n; i++)
            b[i] = a[i];
    }

//AVG for algorithms (random array)
void performance1()
{
   
    int v[ARRAY_MAX_SIZE], v1[ARRAY_MAX_SIZE], k = 5;
    for (int j = 0; j < k; j++)
    {
        for (int i = STEP_SIZE; i <= MAX_SIZE; i = i + STEP_SIZE)
        {
            FillRandomArray(v, i, 0, 10000, false, 0);

            copyArray(v, v1, i);
            bubbleSort(v, i);
            profiler.addSeries("bubble_op", "bubble_assig", "bubble_comp");

            copyArray(v1, v, i);
            selectionSort(v1, i);
            profiler.addSeries("selection_op", "selection_assig", "selection_comp");

            insertionSort(v, i);
            profiler.addSeries("insertion_op", "insertion_assig", "insertion_comp");
        }
    }
    profiler.divideValues("bubble_op", 5);
    profiler.divideValues("bubble_assig", 5);
    profiler.divideValues("bubble_comp", 5);
    

    profiler.divideValues("selection_op", 5);
    profiler.divideValues("selection_assig", 5);
    profiler.divideValues("selection_comp", 5);

    profiler.divideValues("insertion_op", 5);
    profiler.divideValues("insertion_assig", 5);
    profiler.divideValues("insertion_comp", 5);

    profiler.createGroup("operations", "bubble_op", "selection_op", "insertion_op");
    profiler.createGroup("comparations", "bubble_comp", "selection_comp", "insertion_comp");
    profiler.createGroup("assignments", "bubble_assig", "selection_assig", "insertion_assig");

    profiler.showReport();

}



//BEST for algorithms (array sorted in ascending order)
void performance2()
{
  
    int v[ARRAY_MAX_SIZE], v1[ARRAY_MAX_SIZE];
    for (int i = STEP_SIZE; i <= MAX_SIZE; i = i + STEP_SIZE)
    {
        FillRandomArray(v, i, 0, 10000, false, 1);

        copyArray(v, v1, i);
        bubbleSort(v, i);
        profiler.addSeries("bubble_op", "bubble_assig", "bubble_comp");

        copyArray(v1, v, i);
        selectionSort(v1, i);
        profiler.addSeries("selection_op", "selection_assig", "selection_comp");

        insertionSort(v, i);
        profiler.addSeries("insertion_op", "insertion_assig", "insertion_comp");
    }
    profiler.createGroup("operationsBEST", "bubble_op", "selection_op", "insertion_op");
    profiler.createGroup("comparationsBEST", "bubble_comp", "selection_comp", "insertion_comp");
    profiler.createGroup("assignmentsBEST", "bubble_assig", "selection_assig", "insertion_assig");
    profiler.showReport();


}

//WORST for algorithms (array sorted in descending order)
void performance3()
{
    int v[ARRAY_MAX_SIZE], v1[ARRAY_MAX_SIZE];
    for (int i = STEP_SIZE; i <= MAX_SIZE; i = i + STEP_SIZE)
    {
        FillRandomArray(v, i, 0, 10000, false, 2);

        copyArray(v, v1, i);
        bubbleSort(v, i);
        profiler.addSeries("bubble_op", "bubble_assig", "bubble_comp");

        copyArray(v1, v, i);
        selectionSort(v1, i);
        profiler.addSeries("selection_op", "selection_assig", "selection_comp");

        insertionSort(v, i);
        profiler.addSeries("insertion_op", "insertion_assig", "insertion_comp");
    }

    profiler.createGroup("operationsWORST", "bubble_op", "selection_op", "insertion_op");
    profiler.createGroup("comparationsWORST", "bubble_comp", "selection_comp", "insertion_comp");
    profiler.createGroup("assignmentsWORST", "bubble_assig", "selection_assig", "insertion_assig");
    profiler.showReport();
}


int main()
    {
        demonstrate();
        cout << "\n";
        performance1();
        performance2();
        performance3();
    }

/*void benchmark(Profiler& profiler, AnalysisCase whichCase)
    {
        // TODO: Write your benchmarks here, as explained in the readme
        // You should use profiler.startTimer/stopTimer for measuring and plotting measured time
    }
    
 */

