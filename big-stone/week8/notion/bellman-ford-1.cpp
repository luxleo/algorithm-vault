//
// Created by 5600G on 2026-11-25.
//
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1001;
const int INF = 1e9;
int dist[MAXN],nodes,edges;

struct Node
{
    int node_num, cost;
};
vector<Node> adj[MAXN];

void fastIO()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
}

int main()
{
    fastIO();
    cin >> nodes >> edges;
    // 1. 거리 배열 초기화
    // 모든 정점까지의 거리를 아직 도달할 수 없다는 뜻의 INF로 채운다.
    // (참고: memset은 1바이트 단위 초기화이므로 0이나 -1일 때만 사용하고, 특정 값엔 fill이 안전하다.)
    fill(dist, dist+ MAXN, INF);

    // adj[from] = {to, cost} 형태로 출발 정점별 연결된 간선 목록 저장
    for (int i=0; i<edges; i++)
    {
        int from, to, cost;
        cin >> from >> to >> cost;
        adj[from].push_back({to, cost});
    }
    // 3. 시작 정점 설정 (1번 정점을 출발점으로 가정)
    dist[1] = 0;
    queue<int> q; // V번째 라운드에서 갱신된 정점(음수 사이클 연관 정점)을 담을 큐


    // 4. 벨만-포드 핵심 루프: 총 num_node(V)번의 라운드 수행
    // - i = 0 ~ num_node - 2 (총 V-1번): 모든 정점까지의 최단 거리를 확정하는 과정
    // - i = num_node - 1 (마지막 V번째): 음수 사이클 존재 여부를 확인하는 검사 라운드
    for (int i=0; i<nodes; i++)
    {
        // 모든 정점(1번 ~ num_node번)을 순회하며 나가는 간선들을 확인
        for (int here = 1; here <= nodes; here++)
        {
            // 현재 정점(here)에서 출발하는 모든 인접 간선(to, cost)을 확인
            for (Node &node : adj[here])
            {
                // dist[here] != INF 조건이 매우 중요!
                // 아직 출발점에서 here까지 도달한 적도 없는데(INF), 음수 간선을 더해 INF가 줄어드는 현상을 막는다.
                if (dist[here] != INF && dist[here] + node.cost < dist[node.node_num])
                {
                    // V-1번의 라운드가 끝난 후(i == num_node - 1)에도 값이 더 작아진다면
                    // 해당 경로에 음수 사이클이 연결되어 있다는 뜻이다.
                    if (i == nodes - 1) q.push(node.node_num);
                    // 더 짧은 경로를 발견했으므로 최단 거리 갱신 (간선 완화, Edge Relaxation)
                    dist[node.node_num] = dist[here] + node.cost;
                }
            }
        }
    }

    return 0;
}
