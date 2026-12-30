// 26.12.30
#include <bits/stdc++.h>
using namespace std;

int N;
string s;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

bool check(string s){
    stack<char> st;
    for(char c : s){
        if(c == '(') st.push('(');
        else{
            if(st.empty()) return false;
            st.pop();
        }
    }
    return st.empty();
}

int main(){
    fastIO();
    cin >> N;
    for(int i=0; i<N; i++){
        cin >> s;
        if(check(s)) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}
