#include <iostream>
#include <climits>

using namespace std;

class Graph
{
    int n;
    int graph[20][20];

public:
    // Input graph
    void inputGraph()
    {
        cout << "Enter number of vertices: ";
        cin >> n;

        cout << "Enter COST adjacency matrix:\n";
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                cin >> graph[i][j];
    }

    // Find vertex with minimum key
    int minKey(int key[], bool mstSet[])
    {
        int min = INT_MAX, min_index = -1;

        for (int v = 0; v < n; v++)
        {
            if (!mstSet[v] && key[v] < min)
            {
                min = key[v];
                min_index = v;
            }
        }
        return min_index;
    }

    // Print MST
    void printMST(int parent[])
    {
        cout << "\nEdges in Minimum Spanning Tree:\n";
        cout << "Edge\tWeight\n";

        for (int i = 1; i < n; i++)
            cout << parent[i] << " - " << i
                 << "\t" << graph[i][parent[i]] << endl;
    }

    // Prim's Algorithm
    void primMST()
    {
        int parent[20];
        int key[20];
        bool mstSet[20];

        for (int i = 0; i < n; i++)
        {
            key[i] = INT_MAX;
            mstSet[i] = false;
        }

        key[0] = 0;
        parent[0] = -1;

        for (int count = 0; count < n - 1; count++)
        {
            int u = minKey(key, mstSet);
            mstSet[u] = true;

            for (int v = 0; v < n; v++)
            {
                if (graph[u][v] &&!mstSet[v] && graph[u][v] < key[v])
                {
                    parent[v] = u;
                    key[v] = graph[u][v];
                }
            }
        }

        printMST(parent);
    }
};

int main()
{
    Graph g;

    g.inputGraph();
    g.primMST();

    return 0;
}
