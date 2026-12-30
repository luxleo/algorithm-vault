#include <bits/stdc++.h>
using namespace std;

const int MAXN = 51;
int n, target,root,res;
vector<int> mp[MAXN];

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

void dfs(int here){
    if(mp[here].size() == 0) return;
    for(int next : mp[here]) dfs(next);
    mp[here].clear();
}

void count(int here){
    if(mp[here].size() == 0){
        res++;
        return;
    }
    for(int next : mp[here]) count(next);
}

int main(){
    fastIO();
    cin >> n;
    int parent = 0;
    for(int i=0; i<n; i++){
        cin >> parent;
        if(parent == -1) {
            root = i;
            continue;
        }
        mp[parent].emplace_back(i);
    }

    cin >> target;
    dfs(target);
    count(root);

    cout << res << '\n';
    return 0;
}
