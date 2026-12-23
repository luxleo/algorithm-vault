#include <bits/stdc++.h>
using namespace std;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

int cnt[101],s,e,a,b,c,ans;

int main(){
    cin >> a >> b >> c;
    for(int i=0; i<3; i++){
        cin >> s >> e;
        for(int i=s; i<e; i++){
            cnt[i]++;
        }
    }

    for(int i=1; i<101; i++){
        if(cnt[i] == 1) ans += a;
        else if(cnt[i] == 2) ans += b *2;
        else if(cnt[i] == 3) ans += c * 3;
    }

    cout << ans << '\n';
}
