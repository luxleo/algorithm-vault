//
// Created by 5600G on 2026-11-26.
//
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 401;
int N,K,a,b,s,e,t,dist[MAXN][MAXN];

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int main()
{
    fastIO();
    cin >> N >> K;
    for (int i=0; i<K; i++)
    {
        cin >> a >> b;
        // a가 b보다 앞서 발생하면 -1
        dist[a][b] = -1;
        // b가 a보다 뒤에 발생하면 1
        dist[b][a] = 1;
    }

    for (int k=1; k<=N; k++)
    {
        for (int i = 1; i<=N; i++)
            for (int j=1; j<=N; j++)
                if (dist[i][k] == -1 && dist[k][j] == -1)
                    dist[i][j] = -1;
                else if (dist[i][k] == 1 && dist[k][j] == 1)
                    dist[i][j] = 1;
    }

    cin >> t;
    while (t--)
    {
        cin >> s >> e;
        cout << dist[s][e] << '\n';
    }

    return 0;
}
