#include <bits/stdc++.h>
using namespace std;

const int MAXN = 51;
const int dy[4] = {-1,1,0,0}, dx[4] = {0,0,1,-1};
int t,N,M,p,y,x,mp[MAXN][MAXN],vst[MAXN][MAXN];

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

void bfs(int y, int x){
    queue<pair<int,int>> q;
    q.emplace(y,x);
    vst[y][x] = 1;

    while(!q.empty()){
        tie(y,x) = q.front(); q.pop();

        for(int i=0; i<4; i++){
            int ny = y + dy[i], nx = x + dx[i];
            if(ny < 0 || ny >= N || nx < 0 || nx >= M || mp[ny][nx] == 0 || vst[ny][nx] != 0) continue;
            vst[ny][nx] = 1;
            q.emplace(ny,nx);
        }
    }
}

int main(){
    fastIO();
    cin >> t;
    while(t){
        t--;
        memset(mp,0,sizeof(mp));
        memset(vst,0,sizeof(vst));
        int ret = 0;

        cin >> M >> N >> p;
        for(int i=0; i<p; i++){
            cin >> x >> y;
            mp[y][x] = 1;
        }

        for(int i=0; i<N; i++){
            for(int j=0; j<M; j++){
                if(mp[i][j] == 1 && vst[i][j] == 0){
                    ret++;
                    bfs(i,j);
                }
            }
        }

        cout << ret << '\n';
    }
    return 0;
}
