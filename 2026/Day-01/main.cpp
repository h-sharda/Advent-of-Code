#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
  public:
    int part1(vector<int> &nums) {
        unordered_map<int, int> umap;
        int f1 = 0, n1, f2 = 0, n2, f3 = 0, n3;
        
        for (int &num: nums) umap[num]++;
        for (auto &[num, freq]: umap) {
            if (freq > f1) {
                f3 = f2, n3 = n2;
                f2 = f1, n2 = n1;
                f1 = freq, n1 = num;
            } else if (freq > f2) {
                f3 = f2, n3 = n2;
                f2 = freq, n2 = num;
            } else if (freq > f3) {
                f3 = freq, n3 = num;
            }
        }

        return n1 * n2 * n3;
    }

    int part2(vector<int> &nums) {
        unordered_map<int, int> umap;
        int f1 = INT_MAX, n1, f2 = INT_MAX, n2, f3 = INT_MAX, n3;
        
        for (int &num: nums) umap[num]++;
        for (auto &[num, freq]: umap) {
            if (freq < f1) {
                f3 = f2, n3 = n2;
                f2 = f1, n2 = n1;
                f1 = freq, n1 = num;
            } else if (freq < f2) {
                f3 = f2, n3 = n2;
                f2 = freq, n2 = num;
            } else if (freq < f3) {
                f3 = freq, n3 = num;
            }
        }

        return n1 * n2 * n3;
    }    
};

int main() {
    vector<int> nums;

    string line;
    while (cin >> line)
        nums.push_back(stoi(line));

    Solution obj;
    cout << "Part 1: " << obj.part1(nums) << endl;
    cout << "Part 2: " << obj.part2(nums) << endl;

    return 0;
}
