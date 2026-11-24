//
// Created by 5600G on 2026-11-24.
//
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;

// dp[y][x][target]: Stores the minimum energy needed to finish the rest of the song
//                   starting from step 'target', when the LEFT foot is at 'y'
//                   and the RIGHT foot is at 'x'.
// n: total number of steps in the song (up to 100,000)
int n,dp[5][5][MAXN],temp;

// v: stores the sequence of target arrows (1, 2, 3, or 4)
vector<int> v;


void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

// Helper function that calculates the energy cost to move one foot from 'from' to 'to'
int reward(int from, int to) {
    // 1. Moving off the center pad (0) to any arrow always costs 2 energy
    if (from == 0) return 2;

    // 2. Pressing the exact same arrow the foot is already standing on costs 1 energy
    if (from == to) return 1;

    // 3. Moving to the opposite side (1 <-> 3 or 2 <-> 4):
    // Since opposite numbers differ by 2, abs(from - to) == 2 catches both cases! Costs 4 energy.
    if (abs(from - to) == 2) return 4;

    // 4. All remaining valid moves are to adjacent tiles (e.g., Up to Left/Right), costing 3 energy
    return 3;
}

// Recursive DP function:
// - y: current position of the LEFT foot (0..4)
// - x: current position of the RIGHT foot (0..4)
// - target: index of the current arrow we need to press in vector 'v'
int solve(int y, int x, int here)
{
    if (here == n) return 0;
    int &ret = dp[y][x][here];
    if (~ret) return ret;

    // Choice 1: Move the LEFT foot ('y') onto v[target], keeping the RIGHT foot ('x') where it is
    int left = solve(v[here], x, here+1) + reward(y, v[here]);
    // Choice 2: Move the RIGHT foot ('x') onto v[target], keeping the LEFT foot ('y') where it is
    int right = solve(y, v[here], here+1) + reward(x, v[here]);
    return ret = min(left, right);
}

int main()
{
    fastIO();
    while (true)
    {
        cin >> temp;
        if (temp == 0) break;
        v.push_back(temp);
    }

    memset(dp,-1, sizeof(dp));
    n = v.size();

    cout << solve(0,0,0) << '\n';
    return 0;
}
