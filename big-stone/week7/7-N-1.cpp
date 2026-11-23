//
// Created by 5600G on 2026-11-23.
//
#include <bits/stdc++.h>
using namespace std;

void fast() {
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);
    cout.tie(NULL);
}

const int INF = 987654321;

// a[y][x]: The 10x10 paper grid (1 = needs covering, 0 = empty or already covered)
// ret: Stores the minimum number of colored papers found so far (starts at infinity)
// n: Board size (always 10)
int a[104][104], ret = INF, n = 10;

// mp[size]: Tracks how many colored papers of size (size x size) are currently used (max 5 each)
map<int, int> mp;

// Helper 1: Checks if a square paper of size (cnt x cnt) can be placed with top-left corner at (y, x)
bool check(int y, int x, int cnt) {
    // Boundary check: Make sure the paper doesn't stick out past the 10x10 board
    if (y + cnt > n || x + cnt > n) return false;

    // Content check: Every single cell under the paper must be '1' (no '0's allowed)
    for (int i = y; i < y + cnt; i++) {
        for (int j = x; j < x + cnt; j++) {
            if (a[i][j] == 0) return false;
        }
    }
    return true;
}

// Helper 2: Places or removes a paper of size (cnt x cnt) at (y, x)
// - value = 0 means "cover these 1s with a paper"
// - value = 1 means "peel the paper off (backtrack) so other sizes can try"
void draw(int y, int x, int cnt, int value) {
    for (int i = y; i < y + cnt; i++) {
        for (int j = x; j < x + cnt; j++) {
            a[i][j] = value;
        }
    }
}

// Backtracking DFS: Scans the grid left-to-right, top-to-bottom
// (y, x): current cell coordinates, cnt: number of papers placed so far
void dfs(int y, int x, int cnt) {
    // Pruning (Optimization): If we already used >= 'ret' papers, this path cannot beat
    // our best answer, so stop exploring immediately!
    if (cnt >= ret) return;

    // Row Wrap: If 'x' reaches the right edge (10), move to the start of the next row (y + 1, 0)
    if (x == n) {
        dfs(y + 1, 0, cnt);
        return;
    }

    // Base Case (Success): If 'y' reaches 10, we scanned the entire board and covered all '1's!
    // Update the minimum paper count 'ret'.
    if (y == n) {
        ret = min(cnt, ret);
        return;
    }

    // Skip Empty/Covered Cells: If the current cell is 0, no paper can start here—move right.
    if (a[y][x] == 0) {
        dfs(y, x + 1, cnt);
        return;
    }

    // Current cell (y, x) is '1', so we MUST cover it with some paper right now.
    // Try sizes from largest (5x5) down to smallest (1x1) so we find small 'ret' values early.
    for (int _size = 5; _size >= 1; _size--) {
        // Inventory check: We only have 5 papers of each size
        if (mp[_size] == 5) continue;

        // Check if a (_size x _size) paper fits cleanly at (y, x)
        if (check(y, x, _size)) {
            mp[_size]++;                    // 1. Use one paper of this size
            draw(y, x, _size, 0);           // 2. Cover the 1s on the grid (set them to 0)
            dfs(y, x + _size, cnt + 1);     // 3. Jump '_size' columns right and keep searching
            draw(y, x, _size, 1);           // 4. Backtrack: Uncover the grid (restore back to 1)
            mp[_size]--;                    // 5. Backtrack: Return the paper to our inventory
        }
    }
    return;
}

int main() {
    fast();

    // Read the 10x10 board
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
        }
    }

    // Start scanning from the top-left corner (0, 0) with 0 papers used
    dfs(0, 0, 0);

    // If 'ret' never changed from INF, it was impossible to cover all 1s -> print -1
    cout << (ret == INF ? -1 : ret) << "\n";
    return 0;
}