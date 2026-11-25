//
// Created by 5600G on 2026-02-09.
//

/** 다익스트라(Dijkstra) 알고리즘
 * - 모든 간선의 가중치가 0 이상(양수)인 그래프에서 사용한다.
 * - 한 '출발 정점'에서 다른 모든 '정점'까지의 최단 거리를 구한다.
 * - 우선순위 큐(Priority Queue, 최소 힙)를 사용해 매 순간 가장 가까운 정점을 O(log V)에 꺼낸다.
 * - 전체 시간 복잡도: O(E log V) (V: 정점 개수, E: 간선 개수)
 */

#include <iostream>
#include <vector>
#include <queue>
#include <utility> // pair 사용

using namespace std;

const int MAX_N = 1001;      // 최대 정점 번호 (1번 ~ 1000번 사용 가능)
const int INF = 987654321;   // 무한대를 의미하는 큰 값 (두 거리를 더해도 int 오버플로우가 나지 않는 크기)

// adj[u] = {v, w} : u번 정점에서 v번 정점으로 가는 비용이 w인 단방향 간선 목록
vector<pair<int, int>> adj[MAX_N];

// dist[i] : 시작 정점(start)에서 i번 정점까지 가는 현재까지의 최단 거리
vector<int> dist(MAX_N, INF);

void dijkstra(int start) {
    // 우선순위 큐 선언: {누적 비용, 정점 번호} 형태로 저장
    // 기본 priority_queue는 최대 힙(큰 값 우선)이므로,
    // greater<>를 지정해 '누적 비용이 가장 작은 원소'가 top()에 오도록 최소 힙으로 만든다.
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    // 1. 시작 정점 초기화
    dist[start] = 0;         // 출발점에서 자기 자신까지의 거리는 0
    pq.emplace(0, start);    // {비용 0, 시작 정점}을 큐에 삽입

    // 2. 큐가 빌 때까지 가장 가까운 정점부터 차례대로 탐색
    while (!pq.empty()) {
        int here_cost = pq.top().first;   // 현재까지 계산된 start -> here_node 누적 비용
        int here_node = pq.top().second;  // 현재 탐색할 정점 번호

        // [중요 버그 수정] 큐에서 최상단 원소를 꺼냈으므로 반드시 pop()으로 제거해야 한다!
        // 아래 continue문보다 먼저 호출해야 무한 루프에 빠지지 않는다.
        pq.pop();

        // [핵심 가지치기]
        // 큐에 들어간 이후, 다른 더 짧은 경로를 통해 dist[here_node]가 이미 갱신되었다면
        // 지금 꺼낸 here_cost는 낡은(더 비싼) 정보이므로 볼 필요 없이 건너뛴다.
        if (dist[here_node] < here_cost) continue;

        // 3. 현재 정점(here_node)과 연결된 모든 인접 간선 확인
        for (auto &[next_node, cost] : adj[here_node]) {
            int next_cost = here_cost + cost; // here_node를 거쳐 next_node로 가는 새로운 비용

            // 기존에 알던 next_node까지의 거리보다 새로운 경로가 더 짧다면 갱신
            if (dist[next_node] > next_cost) {
                dist[next_node] = next_cost;          // 최단 거리 테이블 업데이트
                pq.emplace(next_cost, next_node);     // 더 짧은 경로를 찾았으므로 큐에 후보 등록
            }
        }
    }
}

int main() {
    // 입출력 속도 향상
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int num_node, num_edge, start_node;
    // 예: 정점 5개, 간선 6개, 시작 정점 1번 입력
    if (!(cin >> num_node >> num_edge >> start_node)) return 0;

    for (int i = 0; i < num_edge; i++) {
        int u, v, w;
        cin >> u >> v >> w;          // u에서 v로 가는 가중치 w (w >= 0)
        adj[u].emplace_back(v, w);   // 양방향 그래프라면 adj[v].emplace_back(u, w); 추가
    }

    dijkstra(start_node);

    // 결과 출력
    for (int i = 1; i <= num_node; i++) {
        if (dist[i] == INF) cout << i << "번 정점: 도달 불가\n";
        else cout << i << "번 정점 최단 거리: " << dist[i] << "\n";
    }

    return 0;
}