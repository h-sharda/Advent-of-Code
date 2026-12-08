#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
  public:
    char find(unordered_map<long long, char> &dp, int n, long long idx) {
        if (dp.count(idx)) return dp[idx];

        long long sum = idx - n + 1;
        long long step = ceil((sqrtl(1 + 8.0L * sum) - 1) / 2);

        long long sumL = step * (step - 1) / 2;
        long long idxL = sumL + n;
        long long idxR = idxL + step - 1;
        long long dist = idxR - idx;
        long long target = step + dist - 1;

        return dp[idx] = find(dp, n, target);
    }


    string eval(string &seed, long long start, long long len) {
        int n = seed.size();
        string ans;
        unordered_map<long long, char> dp;

        for (int i = 0; i < n; i++) dp[i] = seed[i];
        for (int i = 0; i < len; i++) ans.push_back(find(dp, n, start + i - 1));

        return ans;
    }
};

class Input {
  public:
    Input(string &seed, int &start, int &len) {
        string line;
        getline(cin, line);
        seed = line.substr(6);

        start = 0;
        getline(cin, line);
        int i = 16, n = line.size();
        while (i < n) start = start * 10 + line[i++] - '0';

        len = 0;
        getline(cin, line);
        i = 17, n = line.size();
        while (i < n) len = len * 10 + line[i++] - '0';
    }
};

int main() {
    string seed;
    int start, len;

    Input(seed, start, len);
    
    Solution obj;
    cout << "Part 1: " << obj.eval(seed, start, len) << endl;
    cout << "Part 2: " << obj.eval(seed, 100'000'000'000'000 + start, len) << endl;

    return 0;
}