#include <bits/stdc++.h>
using namespace std;

const int MAXN = 65;
int N;
string s;
char a[MAXN][MAXN];

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

string dfs(int y, int x, int size){
    if(size == 1){
        return string(1, a[y][x]);
    }

    char cur = a[y][x];
    string ret = "";

    for(int i=y; i<y+ size; i++)
        for(int j=x; j< x + size; j++)
            if(cur != a[i][j]){
                ret += "(";
                ret += dfs(y,x,size >> 1);
                ret += dfs(y,x+(size >> 1), size >> 1);
                ret += dfs(y+(size >> 1), x, size >> 1);
                ret += dfs(y+(size >> 1), x+(size >> 1), size >> 1);
                ret += ")";
                return ret;
            }

    return string(1, cur);
}

int main(){
    fastIO();
    cin >> N;
    for(int i=0; i<N; i++){
        cin >> s;
        for(int j=0; j<N; j++)
            a[i][j] = s[j];
    }

    cout << dfs(0,0,N) << "\n";
    return 0;
}
