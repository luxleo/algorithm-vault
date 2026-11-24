//
// Created by 5600G on 2026-11-24.
//
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll n,k, dp[101][100001];

struct B
{
    int _time, cost;
};

B a[101], b[101];

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

ll go (int here, int remain)
{
    if (here == n) return 0;
    ll &ret = dp[here][remain];
    if (ret) return ret;
    ret = -1e9;

    if (remain - a[here]._time >=0) ret = max(ret, go(here+1, remain - a[here]._time) + a[here].cost);
    if (remain - b[here]._time >=0) ret = max(ret, go(here+1, remain - b[here]._time) + b[here].cost);

    return ret;
}

int main()
{
    fastIO();
    cin >> n >> k;
    for (int i=0; i<n; i++)
        cin >> a[i]._time >> a[i].cost >> b[i]._time >> b[i].cost;
    cout << go(0, k) << '\n';
    return 0;
}
