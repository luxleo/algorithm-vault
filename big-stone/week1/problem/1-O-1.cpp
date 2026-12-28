#include <bits/stdc++.h>
#include <cstdio>
using namespace std;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

int n;

int main(){
    fastIO();
    while(scanf("%d\n", &n) != EOF){
        int cnt = 1, ret = 1;
        while(true){
            if(cnt % n == 0){
                printf("%d\n", ret);
                break;
            }
            cnt = 10 * cnt + 1;
            ret++;
        }
    }
}
