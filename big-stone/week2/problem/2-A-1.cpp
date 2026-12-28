#include <bits/stdc++.h>
using namespace std;

const int MAXN = 101;
const int dy[4] = {-1,1,0,0}, dx[4] = {0,0,1,-1};
int N,M, mp[MAXN][MAXN];

void fastIO(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

void bfs(int iy, int ix){
    queue<pair<int,int>> q;
    q.emplace(iy,ix);
    mp[iy][ix] = 1;

    while(!q.empty()){
        int y = q.front().first, x = q.front().second;
        q.pop();

        for(int i=0; i<4; i++){
            int ny = y + dy[i], nx = x + dx[i];
            if(ny < 0 || ny >=N || nx < 0 || nx >= M || mp[ny][nx] == 0) continue;
            if(mp[ny][nx] > 1) continue;
            mp[ny][nx] = mp[y][x] + 1;
            q.emplace(ny,nx);
        }
    }
}

int main(){
    fastIO();
    cin >> N >> M;
    for(int i=0; i<N; i++)
        for(int j=0; j<M; j++)
            cin >> mp[i][j];

    bfs(0,0);
    cout << mp[N-1][M-1] << '\n';
    return 0;
}
