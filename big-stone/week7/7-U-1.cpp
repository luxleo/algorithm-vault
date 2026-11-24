//
// Created by 5600G on 2026-11-24.
//
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll N,C, dat[31], ret;
vector<ll> vl,vr;



void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

void go(int here, int limit, vector<ll> &v, ll sum)
{
    if (sum > C) return;
    if (here > limit)
    {
        v.push_back(sum);
        return;
    }

    go(here + 1, limit, v, sum);
    go(here + 1, limit, v, sum+dat[here]);
}

int main()
{
    fastIO();
    cin >> N >> C;
    for (int i=0; i<N; i++) cin >> dat[i];

    go(0,N/2 - 1, vl, 0);
    go(N/2, N-1, vr, 0);

    sort(vl.begin(), vl.end());
    sort(vr.begin(), vr.end());

    for (ll b : vr)
        if (C - b >=0)
            ret += upper_bound(vl.begin(),vl.end(), C-b) - vl.begin();

    cout << ret << '\n';

    return 0;
}
