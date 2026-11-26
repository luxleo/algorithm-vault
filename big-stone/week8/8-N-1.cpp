//
// Created by 5600G on 2026-11-26.
//
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 501;
const int INF = 1e9;

int n,m,x,y,z,s,e;
int adj[MAXN][MAXN], dist[MAXN];

void dijkstra()
{
    fill(dist, dist+MAXN, INF);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    pq.emplace(0,s);
    dist[s] = 0;

    while (!pq.empty())
    {
        int here = pq.top().second;
        int here_cost = pq.top().first;
        pq.pop();

        if (dist[here] != here_cost) continue;

        for (int i=0; i<n; i++)
        {
            // 간선 없으면 패스
            if (adj[here][i] == -1) continue;
            if (dist[i] > here_cost + adj[here][i])
            {
                dist[i] = here_cost + adj[here][i];
                pq.emplace(dist[i], i);
            }
        }
    }
}

/**
 * 최단 경로에 해당하는 모든 간선 다 지워준다
 */
void eraseEdge()
{
    queue<int> q;
    q.push(e);

    while (!q.empty())
    {
        int here = q.front();
        q.pop();

        for (int i=0; i<n; i++)
        {
            if (adj[i][here] != -1 && dist[i] + adj[i][here] == dist[here])
            {
                adj[i][here]=-1;
                q.push(i);
            }
        }
    }
}

void fastIO()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

int main()
{
    fastIO();
    while (true)
    {
        cin >> n >> m;
        if (n == 0 && m == 0) break;
        cin >> s >> e;
        memset(adj, -1, sizeof(adj));

        for (int i=0; i<m; i++)
        {
            cin >> x >> y >> z;
            adj[x][y] = z;
        }
        dijkstra();
        eraseEdge();
        dijkstra();

        cout << (dist[e] == INF ? -1 : dist[e]) << '\n';
    }
    return 0;
}
