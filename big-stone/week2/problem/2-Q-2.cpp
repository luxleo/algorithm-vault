//26.12.30
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 101;
const int dy[4] = {-1,1,0,0}, dx[4] = {0,0,-1,1};
int n,m,mp[MAXN][MAXN], vst[MAXN][MAXN], rep,_prev;

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

void melt(){
    queue<pair<int,int>> q;
    bool flag = false;

    while(!flag){
        rep++;
        q.emplace(0,0);
        memset(vst,0,sizeof(vst));
        int cnt = 0;
        while(!q.empty()){
            int y = q.front().first, x = q.front().second; q.pop();
            for(int i=0; i<4; i++){
                int ny = y + dy[i], nx = x + dx[i];
                if(ny < 0 || ny >= n || nx < 0 || nx >= m || vst[ny][nx]) continue;
                if(mp[ny][nx] == 1){
                    cnt++;
                    mp[ny][nx] =0;
                }
                else q.emplace(ny,nx);
                vst[ny][nx] = 1;
            }
        }
        if(cnt == 0) flag = true;
        else _prev = cnt;
    }
}

int main(){
    fastIO();
    cin >> n >> m;
    for(int i=0; i<n; i++)
        for(int j=0; j<m; j++){
            cin >> mp[i][j];
            // prev 초기 치즈 개수로 초기화
            if(mp[i][j] == 1) _prev++;
        }

    melt();

    cout << rep-1 << '\n' << _prev << '\n';

    return 0;
}
