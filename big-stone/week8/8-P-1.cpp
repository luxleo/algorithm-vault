//
// Created by 5600G on 2026-11-26.
//
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, s, e, m, vst[104], a, b, c, ok;
vector<pair<int,int>> adj[104];
ll dist[104], pay[104];
const ll INF = 1e18;
queue<int> q;

void bellman()
{
    fill(dist, dist + 104, -INF);
    dist[s] = pay[s];

    for (int i=0; i<n; i++)
    {
        for (int here = 0; here<n; here++)
        {
            for (pair<int,int> next: adj[here])
            {
                int there = next.first;
                int cost = next.second;
                if (dist[here] != INF && dist[here] - cost + pay[there] > dist[there])
                {
                    dist[there] = dist[here] - cost + pay[there];
                    if (i == n-1) q.push(here); // 사이클 탐지
                }
            }
        }
    }
}

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int main()
{
    fastIO();
    cin >> n >> s >> e >> m;
    for (int i=0; i<m; i++)
    {
        cin >> a >> b >> c;
        adj[a].emplace_back(b,c);
    }

    for (int i=0; i<n; i++) cin >> pay[i];

    bellman();

    while (!q.empty())
    {
        int here = q.front();
        q.pop();

        for (pair<int,int> next: adj[here])
        {
            int there = next.first;
            if (there == e)
            {
                ok = 1;
                break;
            }
            if (!vst[there])
            {
                vst[there] = true;
                q.emplace(there);
            }
        }
        if (ok) break;
    }
    if (dist[e] == -INF) cout << "gg" << '\n';
    else if (ok) cout << "Gee" << '\n';
    else cout << dist[e] << '\n';
    return 0;
}
