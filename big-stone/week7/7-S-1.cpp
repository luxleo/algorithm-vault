//
// Created by 5600G on 2026-11-23.
//
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2501;
const int INF = 1e9;

int dp[MAXN][MAXN], dp2[MAXN];
string s;

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int go(int here)
{
    // Base Case: Reached the end of the string — 0 pieces left to cut.
    if (here == s.size()) return 0;
    if (dp2[here] != INF) return dp2[here];
    int &ret = dp2[here];

    for (int step = 1; here+step<= s.size(); step++)
        // If the slice s[idx ... idx + step - 1] is a valid palindrome (checked in O(1)!),
        // cut it off (1 piece) and recursively solve the remaining string starting at (idx + step).
        if (dp[here][step]) ret = min(ret, go(here+step) + 1);
    return ret;
}

int main()
{
    fastIO();
    cin >> s;
    for (int i=0; i<s.size(); i++)
        dp[i][1] = 1; // 사이즈 하나 짜리는 모두 펠린드롬
    for (int i=0; i<s.size()-1; i++)
        if (s[i] == s[i+1]) dp[i][2] = 1; // 사이즈 2짜리는 두 값이 같으면 펠린드롬

    for (int _size = 3; _size <= s.size(); _size++)
        for (int i=0; i+_size<=s.size(); i++)
            if (s[i] == s[i+_size-1] && dp[i+1][_size-2]) dp[i][_size] = 1;

    fill(dp2, dp2 + MAXN, INF);

    cout << go(0) << '\n';

    return 0;
}
