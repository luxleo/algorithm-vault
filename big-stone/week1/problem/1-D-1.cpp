#include <bits/stdc++.h>
using namespace std;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

string s;

int main(){
    fastIO();
    cin >> s;
    int l = 0, r = s.length()-1;
    bool flag = false;
    while(l<r){
        if(s[l] == s[r]){
            l++;
            r--;
        } else {
            flag = true;
            break;
        }
    }
    if(flag) cout << 0 << '\n';
    else cout << 1 << '\n';
    return 0;
}
