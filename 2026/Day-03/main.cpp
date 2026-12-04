#include <iostream>
#include <string>
#include <vector>
#include <set>

using namespace std;

class Solution {
  public:
    int part1(vector<string> &trees) {
        int ans = 0;
        int n = trees.size(), m = trees[0].size();

        for (int r1 = 0; r1 < n - 1; r1++) {
            for (int c1 = 0; c1 < m; c1++) {
                if (trees[r1][c1] != '#') continue;
                for (int c2 = c1 + 1; c2 < m; c2++) {
                    if (trees[r1][c2] != '#') continue;

                    int r2 = r1 + c2 - c1;
                    if (trees[r2][c1] == '#' && trees[r2][c2] == '#') ans++;
                }
            }   
        }

        return ans;
    }

    int part2(vector<string> &trees) {
        int ans = 0;
        int n = trees.size(), m = trees[0].size();
        vector<pair<int, int>> pts;
        set<pair<int, int>> s;

        for (int r = 0; r < n; r++) {
            for (int c = 0; c < m; c++) {
                if (trees[r][c] == '#') pts.emplace_back(r, c), s.emplace(r, c);
            }   
        }

        int sz = pts.size();
        for (int i = 0; i < sz; i++) {
            for (int j = i + 1; j < sz; j++) {
                auto [a1, b1] = pts[i];
                auto [a2, b2] = pts[j];

                int a31 = a2 + (b2 - b1), b31 = b2 - (a2 - a1);
                int a41 = a1 + (b2 - b1), b41 = b1 - (a2 - a1);

                if (s.count({a31, b31}) && s.count({a41, b41})) ans++;
                
                int a32 = a2 - (b2 - b1), b32 = b2 + (a2 - a1);
                int a42 = a1 - (b2 - b1), b42 = b1 + (a2 - a1);
                
                if (s.count({a32, b32}) && s.count({a42, b42})) ans++;
            }
        }

        return ans / 4;
    }    
};

int main() {
    vector<string> trees;

    string line;
    while (cin >> line)
        trees.push_back(line);

    Solution obj;
    cout << "Part 1: " << obj.part1(trees) << endl;
    cout << "Part 2: " << obj.part2(trees) << endl;

    return 0;
}
