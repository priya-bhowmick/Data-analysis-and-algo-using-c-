#include <iostream>
#include <climits>
using namespace std;

class Floyd
{
    int n;
    int dist[10][10];

public:
    void readGraph()
    {
        cout << "Enter number of vertices: ";
        cin >> n;

        cout << "Enter adjacency matrix (use 999 for INF):\n";
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                cin >> dist[i][j];
    }

    void compute()
    {
        for (int k = 0; k < n; k++)
        {
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < n; j++)
                {
                    if (dist[i][k] + dist[k][j] < dist[i][j])
                    {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }
    }

    void display()
    {
        cout << "\nAll Pairs Shortest Path Matrix:\n";
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (dist[i][j] == 999)
                    cout << "INF\t";
                else
                    cout << dist[i][j] << "\t";
            }
            cout << endl;
        }
    }
};

int main()
{
    Floyd f;

    f.readGraph();
    f.compute();
    f.display();

    return 0;
}
/*output:
Enter number of vertices: 4
Enter adjacency matrix (use 999 for INF):
0   5   999 10
999 0   3   999
999 999 0   1
999 999 999 0

All Pairs Shortest Path Matrix:
0       5       8       9
INF     0       3       4
INF     INF     0       1
INF     INF     INF     0

--------------------------------
Process exited after 30.41 seconds with return value 0
Press any key to continue . . .
*/
