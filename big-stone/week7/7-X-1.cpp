//
// Created by 5600G on 2026-11-25.
//
#include <bits/stdc++.h>
using namespace std;

// n: total number of jewels (1 to 13)
// m: total number of bags (1 to 10)
// c: maximum weight capacity of each bag (2 to 20)
// dat[i]: weight of the i-th jewel
// dp[here][jwelBit][capacity]: max additional jewels stealable starting from:
//   - here: current bag index (0 to m - 1)
//   - jwelBit: bitmask tracking which jewels have already been stolen (0 to (1<<13) - 1)
//   - capacity: remaining weight space left in the current bag 'here' (0 to c)
const int MAXN = 21;
int n, m, c, dat[14], dp[MAXN][1 << 14][MAXN];

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int go(int here, int mask, int cap)
{
    if (here == m) return 0;

    int &ret = dp[here][mask][cap];
    if (ret) return ret;

    ret = max(ret, go(here+1, mask, c));

    for (int i=0; i<n; i++)
    {
        if ((mask & (1 << i)) == 0)
        {
            if (cap - dat[i] >= 0) ret = max(ret, go(here, mask | (1 << i), cap - dat[i]) + 1);
        }
    }

    return ret;
}

int main()
{
    fastIO();
    cin >> n >> m >> c;
    for (int i=0; i<n; i++) cin >> dat[i];

    cout << go(0,0,c) << '\n';
    return 0;
}
