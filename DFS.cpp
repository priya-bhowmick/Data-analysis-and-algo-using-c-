#include <iostream>
using namespace std;

class Graph
{
private:
    int n;
    int graph[10][10];
    bool visited[10];

public:
    // Constructor
    Graph(int vertices)
    {
        n = vertices;
        for (int i = 0; i < n; i++)
            visited[i] = false;
    }

    // Input adjacency matrix
    void inputGraph()
    {
        cout << "Enter adjacency matrix:\n";
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                cin >> graph[i][j];
    }

    // DFS traversal (recursive)
    void DFS(int v)
    {
        cout << v << " ";  
        visited[v] = true;

        for (int i = 0; i < n; i++)
        {
            if (graph[v][i] == 1 && !visited[i])
            {
                DFS(i);
            }
        }
    }
};

int main()
{
    int n, start;

    cout << "Enter number of vertices: ";
    cin >> n;

    Graph g(n);
    g.inputGraph();

    cout << "Enter starting vertex: ";
    cin >> start;

    cout << "DFS Traversal: ";
    g.DFS(start);

    return 0;
}
