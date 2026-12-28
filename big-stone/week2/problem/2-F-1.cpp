#include <bits/stdc++.h>
using namespace std;

int n,m,J,s,ret;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

int main(){
    fastIO();
    cin >> n >> m >> J;
    int l = 1; // 바구니 왼쪽 끝 칸 위치한 칸 위치
    while(J){
        J--;
        cin >> s;
        if(l <= s && s <= l + (m-1)) continue; // 바구니 안에 바로 떨어지면 안 움직인다.
        if(s < l){
            ret += (l-s);
            l = s;
        } else if(l+(m-1) < s){
            int diff = s - (l + (m-1));
            ret += diff;
            l += diff;
        }
    }
    cout << ret << '\n';
    return 0;
}
