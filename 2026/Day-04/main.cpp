#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
  public:
    int eval(string &str) {
        int n = str.size();
        
        for (int i = 1; i < n; i++) {
            bool valid = true;
            string copy = str;
            for (int j = 0, pos = 0; j < n; j++, pos = (pos + 1) % i) {
                if (copy[pos] == '?') copy[pos] = str[j];
                else if (copy[pos] != str[j] && str[j] != '?') {
                    valid = false;
                    break;
                }
            }
            if (valid) return i;
        }

        return n;
    }

    int part1(vector<string> &barcodes) {
        int ans = 0;

        for (string &str: barcodes) ans += eval(str);

        return ans;
    }

    int part2(vector<string> &barcodes) {
        string str;
        for (string &s: barcodes) str += s;
        
        return eval(str);
    }

};

int main() {
    vector<string> barcodes;

    string line;
    while (cin >> line)
        barcodes.push_back(line);

    Solution obj;
    cout << "Part 1: " << obj.part1(barcodes) << endl;
    cout << "Part 2: " << obj.part2(barcodes) << endl;

    return 0;
}
