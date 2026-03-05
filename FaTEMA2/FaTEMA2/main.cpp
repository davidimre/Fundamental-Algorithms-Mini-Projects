/* Imre David - Andrei, group 30444
   L02- Bottom-Up/Top-Down Build Heap and Heapsort
*/


#include "Profiler.h"
#include <iostream>

using namespace std;

Profiler profiler("direct sorting");

#define ARRAY_MAX_SIZE 10000
#define MAX_SIZE 10000
#define STEP_SIZE 100


void bottomup(int a[ARRAY_MAX_SIZE], int n, int i)
{
    Operation opbottomup_comp = profiler.createOperation("bottomup_comp", n);
    Operation opbottomup_assig = profiler.createOperation("bottomup_assig", n);

    for (int i = (n / 2) - 1; i >= 0; i--)
    {
        int parent = i;
        while (true)
        {
            int biggest = parent;
            int left = 2 * parent + 1;
            int right = 2 * parent + 2;

            if (left < n && a[left] > a[biggest])
            {
                biggest = left;
            }
            opbottomup_comp.count();

            if (right < n && a[right] > a[biggest])
            {
                biggest = right;
            }
            opbottomup_comp.count();

            if (biggest != parent)
            {
                swap(a[parent], a[biggest]);
                opbottomup_assig.count(3);
                parent = biggest;
            }
            else
            {
                break;
            }
        }
    }
}





void topdown(int a[ARRAY_MAX_SIZE], int n, int b[ARRAY_MAX_SIZE])
{
    Operation optopdown_comp = profiler.createOperation("topdown_comp", n);
    Operation optopdown_assig = profiler.createOperation("topdown_assig", n);


    for (int i = 0; i < n; i++)
    {

        b[i] = a[i];
        optopdown_assig.count();


        int child = i;
        int parent = (child - 1) / 2;


        while (child > 0 && b[child] > b[parent])
        {
            optopdown_comp.count();
            swap(b[child], b[parent]);
            optopdown_assig.count(3);

            child = parent;
            parent = (child - 1) / 2;
        }
        optopdown_comp.count();
    }
}



void heapsort(int a[ARRAY_MAX_SIZE], int n, int i)
{
    bottomup(a, n, i);
    for (int i = n - 1; i >= 1; i--)
    {
        swap(a[0], a[i]);
        n--;
        bottomup(a, n, i);
    }
}


void demonstrate()
{
    int a[10] = { 3,5,9,2,8,1,7,12,15,4 };
    int b[10];
    int n = sizeof(a) / sizeof(a[0]);
    int i = 0;



    bottomup(a, n, i);
    cout << "bottomup: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << "\n";

    heapsort(a, n, i);
    cout << "heapsort: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << "\n";

    topdown(a, n, b);
    cout << "topdown: ";
    for (int i = 0; i < n; i++)
        cout << b[i] << " ";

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

//AVG for bottomup and topdown 
void performance()
{

    int v[ARRAY_MAX_SIZE], v1[ARRAY_MAX_SIZE], v2[ARRAY_MAX_SIZE], k = 5;
    for (int j = 100; j < MAX_SIZE; j = j + 100)
    {
        for (int i = 0; i < k; i++)
        {
            FillRandomArray(v, j, 0, 10000, false, 0);

            copyArray(v, v1, j);
            bottomup(v, j, j);
            topdown(v1, j, v2);

        }
    }

    profiler.addSeries("bottomup", "bottomup_assig", "bottomup_comp");
    profiler.addSeries("topdown", "topdown_assig", "topdown_comp");


    profiler.divideValues("bottomup_assig", 5);
    profiler.divideValues("bottomup_comp", 5);


    profiler.divideValues("topdown_assig", 5);
    profiler.divideValues("topdown_comp", 5);


    profiler.createGroup("operations", "bottomup", "topdown");
    profiler.createGroup("comparations", "bottomup_comp", "topdown_comp");
    profiler.createGroup("assignments", "bottomup_assig", "topdown_assig");

    profiler.showReport();
}






int main()
{
    demonstrate();
    cout << "\n";
    performance();
}

/*void benchmark(Profiler& profiler, AnalysisCase whichCase)
    {
        // TODO: Write your benchmarks here, as explained in the readme
        // You should use profiler.startTimer/stopTimer for measuring and plotting measured time
    }

 */