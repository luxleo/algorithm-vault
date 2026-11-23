//
// Created by 5600G on 2026-11-23.
//
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 20;
const int n = 18; // 경기 90분 18구간으로 나눔
bool isP[MAXN];
double a,b, dp[MAXN][MAXN][MAXN];

void era()
{
    fill(isP, isP + MAXN, true);
    isP[0] = 0; isP[1] = 0;
    for (int i=2; i<=MAXN; i++)
        for (int j=i*2; j<=MAXN; j += i)
            isP[j] = false;

}

double go(int idx, int x, int y)
{
    if (idx == n) return isP[x] || isP[y] ? 1.0 : 0.0;
    double &ret = dp[idx][y][x];
    if (ret > -0.5) return ret;
    ret = 0.0;
    ret += go(idx+1, x+1, y) * a * (1-b);
    ret += go(idx+1, x+1, y+1) * a * b;
    ret += go(idx+1, x, y+1) * (1-a) * b;
    ret += go(idx+1, x, y) * (1-a) * (1-b);
    return ret;
}

int main()
{
    scanf("%lf %lf", &a, &b);
    a/=100; b/=100;
    era();
    memset(dp, -1, sizeof(dp));
    printf("%.6lf\n", go(0,0,0));
    return 0;
}
