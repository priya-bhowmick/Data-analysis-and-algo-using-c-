#include <iostream>
using namespace std;

#define INF 999

class FloydWarshall
{
    int n;
    int dist[10][10];
    int next[10][10];   // for path reconstruction

public:
    void readGraph()
    {
        cout << "Enter number of vertices: ";
        cin >> n;

        cout << "Enter adjacency matrix (use 999 for INF):\n";
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                cin >> dist[i][j];
                if (dist[i][j] != INF && i != j)
                    next[i][j] = j;
                else
                    next[i][j] = -1;
            }
        }
    }

    void compute()
    {
        for (int k = 0; k < n; k++)
        {
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    if (dist[i][k] != INF &&
                        dist[k][j] != INF &&
                        dist[i][k] + dist[k][j] < dist[i][j])
                    {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k];
                    }
                }
            }
        }
    }

    void printPath(int u, int v)
    {
        if (next[u][v] == -1)
        {
            cout << "No path";
            return;
        }

        cout << u << " ";
        while (u != v)
        {
            u = next[u][v];
            cout << u << " ";
        }
    }

    void display()
    {
        cout << "\nFinal Distance Matrix:\n";
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (dist[i][j] == INF)
                    cout << "INF\t";
                else
                    cout << dist[i][j] << "\t";
            }
            cout << endl;
        }

        cout << "\nReconstructed Shortest Paths:\n";
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (i != j)
                {
                    cout << "Path from " << i << " to " << j << ": ";
                    printPath(i, j);
                    cout << endl;
                }
            }
        }
    }
};

int main()
{
    FloydWarshall fw;

    fw.readGraph();
    fw.compute();
    fw.display();

    return 0;
}
/* output
Enter number of vertices: 4
Enter adjacency matrix (use 999 for INF):
0   5   999 10
999 0   3   999
999 999 0   1
999 999 999 0

Final Distance Matrix:
0       5       8       9
INF     0       3       4
INF     INF     0       1
INF     INF     INF     0

Reconstructed Shortest Paths:
Path from 0 to 1: 0 1
Path from 0 to 2: 0 1 2
Path from 0 to 3: 0 1 2 3
Path from 1 to 0: No path
Path from 1 to 2: 1 2
Path from 1 to 3: 1 2 3
Path from 2 to 0: No path
Path from 2 to 1: No path
Path from 2 to 3: 2 3
Path from 3 to 0: No path
Path from 3 to 1: No path
Path from 3 to 2: No path

--------------------------------
Process exited after 161.9 seconds with return value 0
Press any key to continue . . .
*/

