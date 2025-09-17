#include <iostream>
#include <vector>
#include <utility>
#include <tuple>
#include <cstring>
#include <algorithm>

using namespace std;

int main()
{
    freopen("in.txt", "r", stdin);
    int N, M;
    cin >> N >> M;
    int adj_mat[N + 1][N + 1];

    for (int i = 0; i <= N; i++)
        for (int j = 0; j <= N; j++)
            adj_mat[i][j] = INT_MAX;

    for (int i = 0; i < M; i++)
    {
        int v1, v2, wt;
        cin >> v1 >> v2 >> wt;
        adj_mat[v1][v2] = wt;
        adj_mat[v2][v1] = wt;
    }

    int wallstr1, wallstr2;
    cin >> wallstr1 >> wallstr2;

    // Floyd-Warshell
    for (int i = 0; i <= N; i++)
        adj_mat[i][i] = 0;

    for (int k = 1; k <= N; k++)
        for (int i = 1; i <= N; i++)
            for (int j = 1; j <= N; j++)
                if ((adj_mat[i][j] > (adj_mat[i][k] + adj_mat[k][j])) && (adj_mat[i][k] != INT_MAX) && (adj_mat[k][j] != INT_MAX))
                    adj_mat[i][j] = (adj_mat[i][k] + adj_mat[k][j]);

    while (true)
    {
        int s, d;
        cin >> s >> d;
        if (s == -1 || d == -1)
            break;

        if (adj_mat[s][wallstr1] == INT_MAX || adj_mat[d][wallstr1] == INT_MAX)
        {
            cout << "No path from " << s << " to " << d << " through the Wall Street" << endl;
            continue;
        }
        int dist1 = adj_mat[s][wallstr1] + adj_mat[wallstr1][wallstr2] + adj_mat[wallstr2][d];
        int dist2 = adj_mat[d][wallstr1] + adj_mat[wallstr1][wallstr2] + adj_mat[wallstr2][s];
        cout << "Shortest Path Weight:";
        if (dist1 < dist2)
            cout << dist1 << endl;
        else
            cout << dist2 << endl;
        cout<<"Path : ";
        
    }

    return 0;
}