//
// Created by 5600G on 2026-11-25.
//
#include <bits/stdc++.h>
using namespace std;

const int max_tree_size = 200002;
int t,n,m,tree[max_tree_size], here;
map<int,int> mp;

void update(int idx, int val)
{
    while (idx < max_tree_size)
    {
        tree[idx] += val;
        tree[idx] += val;
        idx += (idx & -idx);
    }
}

int sum(int idx)
{
    int ret = 0;
    while (idx > 0)
    {
        ret += tree[idx];
        idx -= (idx & -idx);
    }
    return ret;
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
    cin >> t;
    while (t--)
    {
        cin >> n >> m;
        memset(tree,0, sizeof(tree));
        mp.clear();

        int top = 100001;

        for (int i=1; i<=n; i++)
        {
            update(top + i, 1);
            mp[i] = top + i;
        }

        int cur = 0;
        for (int i=0; i<m; i++)
        {
            cin >> cur;
            int idx = mp[cur];

            cout << sum(idx) - 1 << ((i == m - 1) ? '\n' : ' ');
            update(idx, -1);
            --top;
            update(top, 1);
            mp[cur] = top;
        }
    }
    return 0;
}
