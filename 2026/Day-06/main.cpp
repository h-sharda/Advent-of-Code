#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>
#include <unordered_map>

using namespace std;

class Solution {
  public:
    void printGrid(vector<vector<int>> &grid) {
        for (auto &v: grid) {
            for (auto &x: v) cout << x << " ";
            cout << endl;
        }
    }

    void rotate(vector<vector<int>>& grid) {
        int n = grid.size();
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) swap(grid[i][j], grid[j][i]);
        }
        for (int i = 0; i < n; i++) {
            reverse(grid[i].begin(), grid[i].end());
        }
    }

    void flip(vector<vector<int>>& grid) {
        int n = grid.size();
        for (int i = 0; i < n; i++) {
            reverse(grid[i].begin(), grid[i].end());
        }        
    }

    vector<vector<int>> createGrid(unordered_map<int, unordered_set<int>> &umap) {
        int n = sqrt(umap.size());

        vector<vector<int>> grid(n, vector<int>(n));

        for (auto &[key, uset]: umap) {
            if (uset.size() == 2) {
                grid[0][0] = key;
                break;
            }
        }

        for (int c = 0; c < n - 1; c++) {
            for (auto &v: umap[grid[0][c]]) {
                if (umap[v].size() < 4) {
                    grid[0][c + 1] = v;
                    umap[v].erase(grid[0][c]);
                    umap[grid[0][c]].erase(v);
                    break;
                }
            }
        }

        for (int r = 0; r < n - 1; r++) {
            for (int c = 0; c < n; c++) {
                int v = *umap[grid[r][c]].begin();
                grid[r + 1][c] = v;
                umap[v].erase(grid[r][c]);
                umap[grid[r][c]].erase(v);
                if (c) {
                    umap[grid[r + 1][c]].erase(grid[r + 1][c - 1]);
                    umap[grid[r + 1][c - 1]].erase(grid[r + 1][c]);
                }
            }
        }

        return grid;
    }

    int part1(vector<vector<int>> &grid) {
        int mid = grid.size() / 2;
        return grid[mid][mid];
    }


    pair<int, int> transform(int r, int c, int n, int type) {
        switch (type) {
            case 0: return {r, c};
            case 1: return {c, n - 1 - r};
            case 2: return {n - 1 - r, n - 1 - c};
            case 3: return {n - 1 - c, r};
            case 4: return {r, n - 1 - c};
            case 5: return {n - 1 - r, c};
            case 6: return {c, r};
            case 7: return {n - 1 - c, n - 1 - r};
        }
        return {-1, -1};
    }

    pair<int, int> part2(vector<vector<int>> &grid) {
        int n = grid.size();

        pair<int, int> pos[4];

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) pos[0] = {r, c};
                if (grid[r][c] == 2) pos[1] = {r, c};
                if (grid[r][c] == 3) pos[2] = {r, c};
                if (grid[r][c] == 2026) pos[3] = {r, c};
            }
        }
        
        pair<int, int> target[] = {
            {47, 30},
            {29, 59},
            {56, 35}
        };

        for (int t = 0; t < 8; t++) {
            auto p1 = transform(pos[0].first, pos[0].second, n, t);
            auto p2 = transform(pos[1].first, pos[1].second, n, t);
            auto p3 = transform(pos[2].first, pos[2].second, n, t);

            // Convert matrix (row, col) to Cartesian (x, y).
            int dx2 = p2.second - p1.second;
            int dy2 = p1.first - p2.first;

            int dx3 = p3.second - p1.second;
            int dy3 = p1.first - p3.first;

            if (dx2 != target[1].first - target[0].first ||
                dy2 != target[1].second - target[0].second ||
                dx3 != target[2].first - target[0].first ||
                dy3 != target[2].second - target[0].second) {
                continue;
            }

            auto p = transform(pos[3].first, pos[3].second, n, t);

            int x = target[0].first + p.second - p1.second;
            int y = target[0].second + p1.first - p.first;

            return {x, y};
        }

        return {-1, -1};
    }
};

int main() {
    unordered_map<int, unordered_set<int>> umap;

    string line;
    while (cin >> line) {
        int u = 0;
        int n = line.size();
        int i = 0;
        while (line[i] != '-') u = u * 10 + line[i++]  - '0';
        i++;

        while (i < n) {
            int v = 0;
            while (i < n && line[i] != ',') v = v * 10 + line[i++]  - '0';
            umap[u].insert(v);
            umap[v].insert(u);
            i++;
        }
    }

    Solution obj;
    vector<vector<int>> grid = obj.createGrid(umap);
    cout << "Part 1: " << obj.part1(grid) << endl;
    auto[x, y] = obj.part2(grid);
    cout << "Part 2: " << x << "," << y << endl;

    return 0;
}
