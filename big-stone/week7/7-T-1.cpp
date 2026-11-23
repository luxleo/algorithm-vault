//
// Created by 5600G on 2026-11-23.
//
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 101;
const int LIM = 21;
ll N, a[MAXN], dp[MAXN][LIM];

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

ll go(int here, int acc)
{
    if (acc < 0 || acc >= LIM) return 0;
    if (here == N-2)
        return (a[N-1] == acc)? 1 : 0;

    ll &ret = dp[here][acc];
    if (ret) return ret;

    ret += go(here + 1, acc + a[here+1]);
    ret += go(here + 1, acc - a[here + 1]);
    return ret;
}


int main()
{
    fastIO();
    cin >> N;
    for (int i=0; i<N; i++)
        cin >> a[i];
    cout << go(0,a[0]) << '\n';
    return 0;
}
