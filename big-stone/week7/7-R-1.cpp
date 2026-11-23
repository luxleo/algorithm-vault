//
// Created by 5600G on 2026-11-23.
//
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2001;
int n,m,a[MAXN], from,to, dp[MAXN][MAXN];

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int main()
{
    fastIO();
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    // from, to 가 같으면 항상 팰린드롬
    for (int i=0; i<n; i++) dp[i][i] = 1;
    // 1개 차이 날 때, 두 값이 같으면 펠린드롬
    for (int i=0; i<n-1; i++)
        if (a[i] == a[i+1]) dp[i][i+1] = 1;

    // 점화식 파트이다. n(i) == if(a[i]==a[j] and dp[i+1][j-1]])
    // 즉 껍질항이 펠린드롬이고 dp 속이 펠린드롬이면 해당항도 팰린드롬
    for (int _size = 2; _size < n; _size++)
        for (int i=0; i+_size < n; i++)
            if (a[i] == a[i+_size] && dp[i+1][i+_size-1])
                dp[i][i+_size] = 1;

    cin >> m;
    while (m--)
    {
        cin >> from >> to;
        from--; to--;

        cout << dp[from][to] << "\n";
    }
    return 0;
}
