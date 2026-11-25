//
// Created by 5600G on 2026-11-25.
//
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1025;
int n,m, dat[MAXN][MAXN], tree[MAXN][MAXN];

void update(int y, int x, int val)
{
    while (y <= n)
    {
        int col = x;
        while (col <= n)
        {
            tree[y][col] += val;
            col += (col & -col);
        }
        y += (y & -y);
    }
}

int sum(int y, int x)
{
    int ret = 0;
    while (y > 0)
    {
        int col = x;
        while (col > 0)
        {
            ret += tree[y][col];
            col -= (col & -col);
        }
        y -= (y & -y);
    }
    return ret;
}

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

int main()
{
    fastIO();
    cin >> n >> m;

    for (int i=0; i<n; i++)
        for (int j=0; j<m; j++)
        {
            cin >> dat[i+1][j+1];
            update(i+1, j+1, dat[i+1][j+1]);
        }

    while (m--)
    {
        int type = 0;
        cin >> type;
        if (type == 1)
        {
            int y1,x1,y2,x2;
            cin >> y1 >> x1 >> y2 >> x2;
            cout << sum(y2,x2) - sum(y2,x1-1) - sum(y1-1,x2) + sum(y1-1,x1-1) << '\n';
        } else
        {
            int y,x,val;
            cin >> y >> x >> val;
            int diff = val - dat[y][x]; // 순서 주의 해야한다
            update(y,x,diff);
            dat[y][x] = val;
        }
    }
    return 0;
}
