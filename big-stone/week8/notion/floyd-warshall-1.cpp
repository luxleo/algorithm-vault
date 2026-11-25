//
// Created by 5600G on 2026-11-25.
//

/** 플로이드-워셜(Floyd-Warshall) 알고리즘
 * - 그래프의 '모든 정점 쌍 (i, j)' 사이의 최단 거리를 구하는 알고리즘이다.
 * - 음수 가중치가 있는 그래프에서도 정상적으로 최단 거리를 계산할 수 있다.
 * - 단, 음수 사이클이 존재하면 최단 거리가 무한히 작아지므로 유효한 거리를 구할 수 없다.
 *   (반복 종료 후 dist[i][i]가 0보다 작다면 음수 사이클이 존재함을 판별할 수 있다.)
 * - 핵심 점화식: dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
 * - 시간 복잡도: O(V^3)이므로 보통 정점 수(V)가 400~500 이하일 때 사용한다.
 */

#include <iostream>
#include <algorithm> // fill, min 함수 사용을 위해 필수 포함

using namespace std;

const int INF = 1e9;    // 무한대를 의미하는 큰 값 (INF + INF가 int 범위인 약 21억을 넘지 않도록 10억 사용)
const int MAX_N = 204;  // 최대 정점 개수
int dist[MAX_N][MAX_N]; // dist[i][j]: 정점 i에서 정점 j로 가는 현재까지의 최단 거리

int main() {
    // 입출력 속도 향상
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int num_node, num_edge; // num_node: 정점 개수(V), num_edge: 간선 개수(E)
    cin >> num_node >> num_edge;

    // 1. 2차원 거리 배열 초기화
    // 2차원 배열 전체를 특정 정수(INF)로 안전하게 채우려면 fill을 사용해야 한다.
    fill(&dist[0][0], &dist[0][0] + MAX_N * MAX_N, INF);

    // 자기 자신으로 가는 비용(출발점 == 도착점)은 0으로 초기화
    for (int i = 1; i <= num_node; i++) {
        dist[i][i] = 0;
    }

    // 2. 직접 연결된 간선 정보 입력
    for (int i = 0; i < num_edge; i++) {
        int s, e, w; // s: 시작 정점, e: 도착 정점, w: 간선 가중치
        cin >> s >> e >> w;
        // 두 정점 사이에 간선이 여러 개 주어질 수 있으므로 가장 짧은 간선만 남긴다.
        dist[s][e] = min(dist[s][e], w);
    }

    // 3. 플로이드-워셜 핵심 3중 루프: 시간 복잡도 O(V^3)
    // [중요] 경유지 k가 반드시 가장 바깥쪽 루프여야 "1~k번 정점을 경유하는 모든 최적 경로"가 누적된다.
    for (int k = 1; k <= num_node; k++) {          // k: 거쳐 가는 중간 경유지 정점
        for (int i = 1; i <= num_node; i++) {      // i: 출발 정점
            for (int j = 1; j <= num_node; j++) {  // j: 도착 정점
                // i -> k 경로와 k -> j 경로가 모두 실제로 존재할 때만 경유 비용을 비교한다.
                // (이 조건이 없으면 INF + 음수 가중치로 인해 도달 불가능한 경로가 갱신될 수 있다.)
                if (dist[i][k] != INF && dist[k][j] != INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    // (선택 사항) 음수 사이클 존재 여부 확인
    bool has_negative_cycle = false;
    for (int i = 1; i <= num_node; i++) {
        if (dist[i][i] < 0) {
            has_negative_cycle = true;
            break;
        }
    }

    if (has_negative_cycle) {
        cout << "음수 사이클이 존재합니다.\n";
        return 0;
    }

    // 4. 모든 정점 쌍 (i, j) 간의 최단 거리 출력
    for (int i = 1; i <= num_node; i++) {
        for (int j = 1; j <= num_node; j++) {
            // [수정됨] j와 "INF" 사이에 공백 추가
            if (dist[i][j] == INF) cout << i << " " << j << " INF\n";
            else cout << i << " " << j << " " << dist[i][j] << "\n";
        }
    }

    return 0;
}