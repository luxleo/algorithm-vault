#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10001;
int N,M, vst[MAXN],max_n = -987654321;
vector<int> adj[MAXN];
vector<int> ans;


void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

int count(int here){
    int cnt = 1; // 자기 자신 포함
    for(int next : adj[here]){
        if(!vst[next]){
            vst[next] = 1;
            cnt += count(next);
        }
    }
    return cnt;
}

int main(){
    fastIO();
    cin >> N >> M;
    for(int i=0; i<M; i++){
        int a=0,b=0;
        cin >> a >> b;
        adj[a].emplace_back(b);
        adj[b].emplace_back(a);
    }

    return 0;
}
