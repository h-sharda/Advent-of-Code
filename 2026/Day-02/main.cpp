#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
  public:
    int map(char ch) {
        if (ch == 'r') return 1;
        if (ch == 'o') return 2;
        if (ch == 'y') return 3;
        if (ch == 'g') return 4;
        if (ch == 'b') return 5;
        return 6;
    }

    int diff(char curr, char target) {
        int ans = map(target) - map(curr);
        return ans > 0 ? ans : 6 + ans;
    }

    int part1(string &str) {
        int ans = 0;
        char curr = 'r';
        
        for (char &ch: str) {
            ans += diff(curr, ch);
            curr = ch;
        }

        return ans;
    }

    int part2(string &str) {
        int r = 0, o = 0, y = 0, g = 0, b = 0, v = 0;
        
        for (char &ch: str) {
            if (ch == 'r') r++;
            else if (ch == 'o') o++;
            else if (ch == 'y') y++;
            else if (ch == 'g') g++;
            else if (ch == 'b') b++;
            else v++;
        }

        int ans = r * 6;
        char curr = 'r';

        vector<pair<char, int>> freqs = {
            {'v', v}, {'b', b}, {'g', g}, {'y', y}, {'o', o}
        };

        for (auto &[ch, freq]: freqs) {
            ans += diff(curr, ch);
            ans += (freq - 1) * 6;
            curr = ch;
        }

        return ans;
    }
};

int main() {
    string str;
    cin >> str;

    Solution obj;
    cout << "Part 1: " << obj.part1(str) << endl;
    cout << "Part 2: " << obj.part2(str) << endl;

    return 0;
}
