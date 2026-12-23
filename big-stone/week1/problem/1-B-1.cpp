#include <bits/stdc++.h>
using namespace std;

string s;
int cnt[26];

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

int main(){
    fastIO();
    cin >> s;
    for(char c: s){
        cnt[c - 'a']++;
    }
    for(int c : cnt)
        cout << c << " ";
    cout << '\n';
}
