#include <iostream>
#include <climits>
using namespace std;

class Dijkstra
{
    int n;
    int graph[10][10];
    int dist[10];
    int visited[10];
    int parent[10];

public:
    void readGraph()
    {
        cout << "Enter number of vertices: ";
        cin >> n;

        cout << "Enter adjacency matrix:\n";
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                cin >> graph[i][j];
    }

    int minDistance()
    {
        int min = INT_MAX, index = -1;
        for (int i = 0; i < n; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                index = i;
            }
        }
        return index;
    }

    void calculate(int src)
    {
        for (int i = 0; i < n; i++)
        {
            dist[i] = INT_MAX;
            visited[i] = 0;
            parent[i] = -1;
        }

        dist[src] = 0;

        for (int count = 0; count < n - 1; count++)
        {
            int u = minDistance();
            visited[u] = 1;

            for (int v = 0; v < n; v++)
            {
                if (!visited[v] && graph[u][v] &&
                    dist[u] != INT_MAX &&
                    dist[u] + graph[u][v] < dist[v])
                {
                    dist[v] = dist[u] + graph[u][v];
                    parent[v] = u;
                }
            }
        }

        printResult(src);
    }

    void printPath(int v)
    {
        if (v == -1)
            return;
        printPath(parent[v]);
        cout << v << " ";
    }

    void printResult(int src)
    {
        cout << "\nVertex\tDistance\tPath\n";
        for (int i = 0; i < n; i++)
        {
            cout << i << "\t" << dist[i] << "\t\t";
            printPath(i);
            cout << endl;
        }
    }
};

int main()
{
    Dijkstra d;
    int source;

    d.readGraph();

    cout << "Enter source vertex: ";
    cin >> source;

    d.calculate(source);

    return 0;
}
/*
  output :
  Enter number of vertices: 5
Enter adjacency matrix:
0 10 0 30 100
10 0 50 0 0
0 50 0 20 10
30 0 20 0 60
100 0 10 60 0
Enter source vertex: 0

Vertex  Distance        Path
0       0               0
1       10              0 1
2       50              0 3 2
3       30              0 3
4       60              0 3 2 4

--------------------------------
Process exited after 39.1 seconds with return value 0
Press any key to continue . . .

*/
