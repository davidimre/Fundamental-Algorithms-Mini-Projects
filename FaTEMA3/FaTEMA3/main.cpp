/* Imre David - Andrei, group 30444
   L03- Heapsort vs Quicksort, hybridization, Quickselect..
*/

#include "Profiler.h"
#include <iostream>

using namespace std;

Profiler profiler("direct sorting");

#define ARRAY_MAX_SIZE 10000
#define MAX_SIZE 3000
#define STEP_SIZE 100

int partition1(int a[ARRAY_MAX_SIZE], int l, int r, int n)
{
    Operation opquicksort = profiler.createOperation("quicksort", n);

    int x = a[r];
    int i = l - 1;
    for (int j = l; j <= r - 1; j++)
    {
        if (a[j] <= x) {
            i++;
            swap(a[i], a[j]);
            opquicksort.count(3);
        }
    }
    swap(a[i + 1], a[r]);
    opquicksort.count(3);
    return i + 1;
}

int partition2(int a[ARRAY_MAX_SIZE], int l, int r, int n)
{
    Operation opquicksort2 = profiler.createOperation("quicksort2", n);

    int x = a[r];
    int i = l - 1;
    for (int j = l; j <= r - 1; j++)
    {
        if (a[j] <= x) {
            i++;
            swap(a[i], a[j]);
            opquicksort2.count(3);
        }
    }
    swap(a[i + 1], a[r]);
    opquicksort2.count(3);
    return i + 1;
}

int median_of_three(int a[ARRAY_MAX_SIZE], int l, int r) 
{
    int mid = l + (r - l) / 2;

    if (a[l] > a[mid]) swap(a[l], a[mid]);
    if (a[l] > a[r]) swap(a[l], a[r]);
    if (a[mid] > a[r]) swap(a[mid], a[r]);

    swap(a[mid], a[r]);
    return r; 
}


void quicksort1(int a[ARRAY_MAX_SIZE], int l, int r, int n)
{
    // TODO: Quick sort1 implementation here (pivot chosen as last element(right))

    int x = 0;
    x = a[r];
    int i = l - 1;

    if (l < r) 
    {
        i = partition1(a, l, r, n);
        quicksort1(a, l, i - 1, n);
        quicksort1(a, i + 1, r, n);
    }

}

void quicksort2(int a[ARRAY_MAX_SIZE], int l, int r, int n) 
{
    // TODO: Quick sort2 implementation here(pivot chosen as middle element for best case)

    if (l < r) 
    {
        median_of_three(a, l, r);
        int i = partition2(a, l, r, n);
        quicksort2(a, l, i - 1, n);
        quicksort2(a, i + 1, r, n);
    }
}



int quickselect(int a[ARRAY_MAX_SIZE], int l, int r, int k)
{

    // TODO: Quick select implementation here

    if (l <= r) {

        int i = partition1(a, l, r, r - l + 1);


        if (i == k) {
            return a[i];
        }

        else if (k < i) {
            return quickselect(a, l, i - 1, k);
        }

        else {
            return quickselect(a, i + 1, r, k);
        }
    }
    return -1;
}


void bottomup(int a[ARRAY_MAX_SIZE], int n, int i, int size, Operation& opbottomup_comp, Operation& opbottomup_assig, bool count_operations)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && a[left] > a[largest])
    {
        largest = left;
    }

    if (count_operations && left < n)
    {
        opbottomup_comp.count();
    }

    if (right < n && a[right] > a[largest])
    {
        largest = right;
    }

    if (count_operations && right < n)
    {
        opbottomup_comp.count();
    }

    if (largest != i)
    {
        swap(a[i], a[largest]);
        if (count_operations)
        {
            opbottomup_assig.count(3);
        }
        bottomup(a, n, largest, size, opbottomup_assig, opbottomup_comp, count_operations);
    }
}


void heapsort(int a[ARRAY_MAX_SIZE], int n)
{
    Operation opbottomup_comp = profiler.createOperation("bottomup_comp", n);
    Operation opbottomup_assig = profiler.createOperation("bottomup_assig", n);
    Operation opheapsort = profiler.createOperation("heapsort", n);

    for (int i = n / 2 - 1; i >= 0; i--)
    {
        bottomup(a, n, i, n, opbottomup_assig, opbottomup_comp, true);
    }

    for (int i = n - 1; i > 0; i--)
    {
        swap(a[0], a[i]);
        opheapsort.count(3);
        bottomup(a, i, 0, n, opbottomup_assig, opbottomup_comp, true);
    }
}



void hybridizedQuickSort(int* values, int n)
{
    // TODO: Hybridized quick sort implementation here
}

void demonstrate()
{
    // TODO: Write a small demo for each sorting method here


    int a[10] = { 10,2,5,14,7,3,6,1,8 };
    int n = sizeof(a) / sizeof(a[0]);

    quicksort1(a, 0, n - 1, n);
    cout << "quicksort: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << "\n";


    int k = 7;
    int kthSmallest = quickselect(a, 0, n - 1, k);
    cout << "The " << k + 1 << "-th smallest element (quickselect) is: " << kthSmallest << "\n";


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


void copyArray(int a[ARRAY_MAX_SIZE], int b[ARRAY_MAX_SIZE], int n)
{
    for (int i = 0; i < n; i++)
        b[i] = a[i];
}

//quicksort vs heapsort in average case(random array)
void performance1()
{

    int v[ARRAY_MAX_SIZE], v1[ARRAY_MAX_SIZE], k = 5;
    for (int j = STEP_SIZE; j <= MAX_SIZE; j = j + STEP_SIZE)
    {
        for (int i = 0; i < k; i++)
        {
            FillRandomArray(v, j, 0, 10000, false, 0);

            copyArray(v, v1, j);
            heapsort(v, j);
            quicksort1(v1, 0, j - 1, j);
        }
    }


    profiler.divideValues("bottomup_assig", 5);
    profiler.divideValues("bottomup_comp", 5);
    profiler.divideValues("quicksort", 5);
    profiler.divideValues("heapsort", 5);

    profiler.addSeries("bottomup", "bottomup_assig", "bottomup_comp");
    profiler.addSeries("heapsortTOTAL", "heapsort", "bottomup");

    profiler.createGroup("operations", "heapsortTOTAL", "quicksort");

    profiler.showReport();
}


//quicksort best(sorted array ascending + pivot middle)
void performance2()
{

    int v[ARRAY_MAX_SIZE], v1[ARRAY_MAX_SIZE], k = 5;
    for (int j = STEP_SIZE; j <= MAX_SIZE; j = j + STEP_SIZE)
    {
        
        for (int i = 0; i < k; i++)
        {
            FillRandomArray(v, j, 0, 10000, false, 1);
            
            copyArray(v, v1, j);
            heapsort(v, j);
            quicksort2(v1, 0, j - 1, j);
        }
    }


    profiler.divideValues("bottomup_assig", 5);
    profiler.divideValues("bottomup_comp", 5);
    profiler.divideValues("quicksort2", 5);
    profiler.divideValues("heapsort", 5);

    profiler.addSeries("bottomup", "bottomup_assig", "bottomup_comp");
    profiler.addSeries("heapsortTOTAL", "heapsort", "bottomup");

    profiler.createGroup("operations", "heapsortTOTAL", "quicksort2");

    profiler.showReport();
}

//quicksort worst (sorted array descending)
void performance3()
{

    int v[ARRAY_MAX_SIZE], v1[ARRAY_MAX_SIZE], k = 5;
    for (int j = STEP_SIZE; j <= MAX_SIZE; j = j + STEP_SIZE)
    {
        for (int i = 0; i < k; i++)
        {
            FillRandomArray(v, j, 0, 10000, false, 1);
            reverse(v, v + j);
            copyArray(v, v1, j);
            heapsort(v, j);
            quicksort1(v1, 0, j - 1, j);
        }
    }


    profiler.divideValues("bottomup_assig", 5);
    profiler.divideValues("bottomup_comp", 5);
    profiler.divideValues("quicksort", 5);
    profiler.divideValues("heapsort", 5);

    profiler.addSeries("bottomup", "bottomup_assig", "bottomup_comp");
    profiler.addSeries("heapsortTOTAL", "heapsort", "bottomup");

    profiler.createGroup("operations", "heapsortTOTAL", "quicksort");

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

/*
void benchmark(Profiler& profiler, AnalysisCase whichCase)
{
    // TODO: Write your benchmarks here, as explained in the readme
    // You should use profiler.startTimer/stopTimer for measuring and plotting measured time
}
*/
