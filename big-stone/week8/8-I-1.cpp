//
// Created by 5600G on 2026-11-25.
//
#include <bits/stdc++.h>
#define max_n 200004
#define ll long long
const ll mod = 1e9 + 7; // 1,000,000,007
using namespace std;

ll ret = 1; // Stores the running product of planting costs (starts at 1 for multiplication)

// Two Fenwick Trees indexed by coordinate (1 to 200,001):
vector<ll> tree_cnt(max_n, 0);   // Tracks HOW MANY trees are planted at each coordinate
vector<ll> tree_cord(max_n, 0);  // Tracks the SUM OF COORDINATES of trees planted at each spot

void update(vector<ll> &tree, int idx, ll val)
{
    while (idx< tree.size())
    {
        tree[idx] += val;
        idx += (idx & -idx);
    }
}

ll sum(vector<ll> &tree, int idx)
{
    ll res = 0;
    while (idx > 0)
    {
        res += tree[idx];
        idx -= (idx & -idx);
    }
    return res;
}

ll query(vector<ll> &v, int left, int right)
{
    if (left > right) return 0;
    return sum(v, right) - sum(v, left - 1);
}

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int main() {
    // Fast I/O is helpful since N can be up to 200,000
    fastIO();

    int n, pos;
    cin >> n;

    for (int i = 1; i <= n; i++) {
        cin >> pos;

        // Coordinates can be 0 (0 <= X[i] < 200,000), but Fenwick Trees require 1-based indexing.
        // Shifting every coordinate by +1 maps [0..199,999] safely into [1..200,000].
        pos++;

        // Tree #1 costs 0 to plant and isn't included in the product, so only calculate from i = 2 onward
        if (i != 1) {
            // 1. Distance sum to all previously planted trees to the LEFT [1, pos - 1]:
            //    (number of left trees) * pos - (sum of left coordinates)
            ll left = pos * query(tree_cnt, 1, pos - 1) - query(tree_cord, 1, pos - 1);

            // 2. Distance sum to all previously planted trees to the RIGHT [pos + 1, max_n - 1]:
            //    (sum of right coordinates) - (number of right trees) * pos
            ll right = query(tree_cord, pos + 1, max_n - 1) - pos * query(tree_cnt, pos + 1, max_n - 1);

            // Total cost for tree i is (left + right). Take % mod BEFORE multiplying to prevent overflow!
            ret *= (left + right) % mod;
            ret %= mod;
        }

        // Plant the current tree into both Fenwick Trees so future trees can measure distance to it:
        update(tree_cnt, pos, 1);     // 1 more tree exists at 'pos'
        update(tree_cord, pos, pos);  // Add its shifted coordinate 'pos' to the coordinate sum
    }

    cout << ret << "\n";
    return 0;
}
