#include <iostream>
using namespace std;

#define TRUE 1
#define FALSE 0
#define MAX 100

class Edge
{
public:
    int Vi, Vj;
    int weight;
    int select;
};

class KruskalGraph
{
    int N;
    int L[MAX][MAX];
    int Tree[MAX][MAX], Temp[MAX][MAX], Anew[MAX][MAX];
    Edge E[4900];
    int no_of_edge;

public:
    void inputGraph()
    {
        cout << "Enter the number of vertices: ";
        cin >> N;

        cout << "\nEnter the Length Matrix:\n";
        for (int i = 1; i <= N; i++)
            for (int j = 1; j <= N; j++)
                cin >> L[i][j];
    }

    void sortEdges()
    {
        Edge temp;
        for (int i = 1; i <= no_of_edge - 1; i++)
            for (int j = 1; j <= no_of_edge - i; j++)
                if (E[j].weight > E[j + 1].weight)
                {
                    temp = E[j];
                    E[j] = E[j + 1];
                    E[j + 1] = temp;
                }
    }

    void kruskal()
    {
        int i, j, k = 1, l = 1;
        int ii, jj, kk, p, flag;
        int mincost = 0;

        /* Build edge list */
        for (i = 1; i <= N - 1; i++)
            for (j = 1; j <= N; j++)
                if (L[i][j] != 0)
                {
                    E[k].Vi = i;
                    E[k].Vj = j;
                    E[k].weight = L[i][j];
                    E[k].select = FALSE;
                    k++;
                }

        no_of_edge = k - 1;

        if (no_of_edge < N - 1)
        {
            cout << "No Spanning Tree Possible\n";
            return;
        }

        sortEdges();

        /* Initialize Tree */
        for (i = 1; i <= N; i++)
            for (j = 1; j <= N; j++)
                Tree[i][j] = 0;

        k = 1;
        while (k < N)
        {
            /* Copy Tree to Temp */
            for (i = 1; i <= N; i++)
                for (j = 1; j <= N; j++)
                    Temp[i][j] = Tree[i][j];

            ii = E[l].Vi;
            jj = E[l].Vj;
            Temp[ii][jj] = 1;

            /* Warshall Algorithm (Cycle Detection) */
            for (kk = 1; kk <= N; kk++)
            {
                for (i = 1; i <= N; i++)
                    for (j = 1; j <= N; j++)
                        Anew[i][j] = Temp[i][j] || (Temp[i][kk] && Temp[kk][j]);

                for (i = 1; i <= N; i++)
                    for (j = 1; j <= N; j++)
                        Temp[i][j] = Anew[i][j];
            }

            flag = FALSE;
            for (p = 1; p <= N; p++)
            {
                if (Temp[p][p] == 1)
                {
                    flag = TRUE;
                    break;
                }
            }

            if (flag == FALSE)
            {
                Tree[ii][jj] = 1;
                E[l].select = TRUE;
                k++;
            }
            l++;
        }

        cout << "\nSelected Edges:\n";
        for (i = 1; i <= no_of_edge; i++)
            if (E[i].select == TRUE)
            {
                cout << "(" << E[i].Vi << ", " << E[i].Vj << ")\n";
                mincost += E[i].weight;
            }

        cout << "\nMinimum Cost = " << mincost << endl;
    }
};

int main()
{
    KruskalGraph g;
    g.inputGraph();
    g.kruskal();
    return 0;
}
