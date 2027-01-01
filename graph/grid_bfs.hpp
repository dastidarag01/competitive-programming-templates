#pragma once
#include <array>
#include <queue>
#include <string>
#include <utility>
#include <vector>

/*
 * 4-directional Grid BFS with obstacles — 0-based [0, rows - 1] x [0, cols - 1].
 * Complexity: O(rows * cols).
 * Notes: Blocked or unreachable cells (or invalid/blocked start) have distance -1.
 * Usage:
 *   vector<vector<int>> dist = gridBfs(grid, startR, startC);      // '#' blocked
 *   vector<vector<int>> d2 = gridBfs(grid, startR, startC, 'X');   // custom wall
 */
inline vector<vector<int>> gridBfs(
    const vector<string>& grid,
    int startR,
    int startC,
    char blocked = '#'
) {
    int rows = static_cast<int>(grid.size());
    int cols = (rows > 0) ? static_cast<int>(grid[0].size()) : 0;
    vector<vector<int>> dist(rows, vector<int>(cols, -1));
    if (startR < 0 || startR >= rows || startC < 0 || startC >= cols) return dist;
    if (grid[startR][startC] == blocked) return dist;

    constexpr array<int, 4> dr = {1, -1, 0, 0};
    constexpr array<int, 4> dc = {0, 0, 1, -1};

    queue<pair<int, int>> q;
    dist[startR][startC] = 0;
    q.push({startR, startC});

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();
        for (int dir = 0; dir < 4; dir++) {
            int nr = r + dr[dir];
            int nc = c + dc[dir];
            if (nr >= 0 && nr < rows && nc >= 0 && nc < cols &&
                grid[nr][nc] != blocked && dist[nr][nc] == -1) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

/*
 * 4-directional Grid BFS on an empty rows x cols grid — 0-based.
 * Usage:
 *   vector<vector<int>> dist = gridBfs(rows, cols, startR, startC);
 */
inline vector<vector<int>> gridBfs(int rows, int cols, int startR, int startC) {
    vector<string> emptyGrid(rows, string(cols, '.'));
    return gridBfs(emptyGrid, startR, startC, '#');
}
