#include <iostream>
#include <queue>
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

    // BFS traversal
    void BFS(int start)
    {
        queue<int> q;
        visited[start] = true;
        q.push(start); // add elememt at the rear end

        cout << "BFS Traversal: ";

        while (!q.empty())
        {
            int v = q.front();
            q.pop();
            cout << v << " ";

            for (int i = 0; i < n; i++)
            {
                if (graph[v][i] == 1 && !visited[i])
                {
                    visited[i] = true;
                    q.push(i);
                }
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

    g.BFS(start);

    return 0;
}
