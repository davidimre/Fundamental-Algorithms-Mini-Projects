/* Imre David - Andrei, group 30444
   L10 - DFS
*/

#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

struct Node {
    int id;
    int color; 
    Node* parent;
    vector<Node*> adj;
    Node(int id) : id(id), color(0), parent(nullptr) {}
};

struct Graph {
    int nrNodes;
    vector<Node*> nodes;

    Graph(int n) : nrNodes(n) {
        for (int i = 0; i < n; i++) 
        {
            nodes.push_back(new Node(i));
        }
    }
};

void addEdge(Graph* graph, int u, int v) 
{
    graph->nodes[u]->adj.push_back(graph->nodes[v]);
}

void printGraph(Graph* graph) 
{
    for (Node* node : graph->nodes)
    {
        cout << node->id << ": ";
        for (Node* adjNode : node->adj)
        {
            cout << adjNode->id << " ";
        }
        cout << endl;
    }
}

void dfsVisit(Graph* graph, Node* u) 
{
    u->color = 1; 
    cout << "Visited vertex " << u->id << endl;

    for (Node* v : u->adj) 
    {
        if (v->color == 0) 
        {
            v->parent = u;
            dfsVisit(graph, v);
        }
    }

    u->color = 2; 
    cout << "Finished vertex " << u->id << endl;
}

void printTree(Node* node, int depth = 0)
{
    cout << string(depth * 4, ' ') << node->id << endl;

    for (Node* child : node->adj) 
    {
        if (child->parent == node) 
        {
            printTree(child, depth + 1);
        }
    }
}

void dfs(Graph* graph) 
{
    for (Node* node : graph->nodes) 
    {
        node->color = 0; 
        node->parent = nullptr;
    }

    for (Node* node : graph->nodes) 
    {
        if (node->color == 0) 
        {
            dfsVisit(graph, node);
        }
    }

    cout << "\nTree Resulted from DFS (Parent Array):\n";

    for (Node* node : graph->nodes) 
    {
        if (node->parent != nullptr) 
        {
            cout << "Vertex " << node->id << " -> Parent: " << node->parent->id << endl;
        }
        else {
            cout << "Vertex " << node->id << " -> Parent: NULL" << endl;
        }
    }

    cout << "\nTree Representation:\n";

    for (Node* node : graph->nodes)
    {
        if (node->parent == nullptr) 
        {
            printTree(node);
        }
    }
}

void demonstrate() 
{
    Graph graph(6); 
    addEdge(&graph, 0, 1);
    addEdge(&graph, 0, 2);
    addEdge(&graph, 1, 3);
    addEdge(&graph, 1, 4);
    addEdge(&graph, 2, 5);

    cout << "Initial Graph (Adjacency Lists):\n";
    printGraph(&graph);

    cout << "\nRunning Depth-First Search...\n";
    dfs(&graph);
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
