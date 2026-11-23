//
// Created by 5600G on 2026-11-23.
//
#include <bits/stdc++.h>
using namespace std;

int a,b,c,d;
queue<pair<int,int>> q;
map<pair<int,int>,int> mp; // map 의 key 값으로 참조형 자료형을 사용할 수 있다.

void work(int x, int y, int d)
{
    if (mp[{x,y}]) return; // 이미 최단거리로 방문 했기 때문에 반환처리한다.
    mp[{x,y}] = d+1;
    q.emplace(x,y);
}

int bfs(int x, int y)
{
    mp[{x,y}] = 1; // 임의의 mp[{x,y}] 의 값이 0인 경우 방문하지 않았음을 의미힌다.
    q.emplace(x,y);

    while (!q.empty())
    {
        x = q.front().first;
        y = q.front().second;
        q.pop();

        const int current = mp[{x,y}];
        work(a,y,current); // A 물병을 a의 양으로 가득채운다.
        work(x,b,current); // B 물병을 b의 양으로 가득채운다.
        work(0,y,current); // A 물병 비우기
        work(x,0,current);
        work(min(x+y,a), max(0,x+y-a),current); // B 물병을 A에 가능한한 많이 넣는다.
        work(max(0,x+y-b), min(b, x+y), current);
    }

    if (mp[{c,d}]) return mp[{c,d}] - 1; // 최초 부터 +1 을 할당하였으므로 -1 해주어야한다.
    return -1;
}

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int main()
{
    fastIO();
    cin >> a >> b >> c >> d;
    cout << bfs(0,0);
    return 0;
}
