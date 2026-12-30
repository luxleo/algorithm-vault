#include <bits/stdc++.h>
using namespace std;

string s;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

bool check(const string &s){
    stack<char> st;
    for(char c : s){
        if(c == '(' || c == '[') st.push(c);
        else if (c == ')'){
            if(st.empty() || st.top() != '(') return false;
            else st.pop();
        } else if( c== ']')
            if(st.empty() || st.top() != '[') return false;
            else st.pop();
    }
    return st.empty();
}

int main(){
    fastIO();
    while(getline(cin,s) && s != "."){
        if(check(s)) cout << "yes\n";
        else cout << "no\n";
    }
    return 0;
}
