//
// Created by 5600G on 2026-11-25.
//
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n,m,k;
ll a,b,c,temp;
vector<ll> tree,dat;

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

void update(ll idx, ll val)
{
    while (idx < tree.size())
    {
        tree[idx] += val;
        idx += (idx & -idx);
    }
}

ll sum(ll idx)
{
    ll ret = 0;
    while (idx > 0)
    {
        ret += tree[idx];
        idx -= (idx & -idx);
    }
    return ret;
}

int main()
{
    fastIO();
    cin >> n >> m >> k;
    dat.resize(n+1);
    tree.resize(n+1);

    for (int i=0; i<n; i++)
    {
        cin >> temp;
        dat[i+1] = temp;
        update(i+1, temp);
    }
    m+=k;

    while (m--)
    {
        cin >> a;
        if (a == 1)
        {
            cin >> b >> c;
            ll diff = c- dat[b];
            dat[b] = c;
            update(b, diff);
        }else
        {
            cin >> b >> c;
            cout << sum(c) - sum(b-1) << '\n';
        }
    }
    return 0;
}
