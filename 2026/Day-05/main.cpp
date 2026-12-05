#include <iostream>
#include <string>
#include <vector>
#include <unordered_set>

using namespace std;

class Solution {
  public:
    int oct(int num) {
        int ans = 0, pow = 1;
        while (num > 0) {
            ans += pow * (num % 8);
            num /= 8;
            pow *= 10;
        }

        return ans;
    }

    int eval(int num, string &str) {
        int n = str.size();
        int ans = 0;
        
        if (n == 1) ans = num * 10 + str[0] - '0';
        
        else if (n == 2) {
            if (str[0] == '*') ans = num * (str[1] - '0');
            else ans = num / (str[1] - '0');
        } 
        
        else if (str == "oct") ans = oct(num);
        else if (str == "bksp") ans = num / 10;
        
        else {
            string s = to_string(num);
            char target = str[0], replace = str[3];
            for (char &ch: s) if (ch == target) ch = replace;

            ans = stoi(s);
        }
        
        return ans > 9999 ? num : ans;
    }

    int part1(vector<string> &presses) {
        unordered_set<int> uset;
        uset.insert(0);

        for (int i = 0; i < 3; i++) {
            unordered_set<int> temp = uset;
            for (string &str: presses) for (auto &num: temp) uset.insert(eval(num, str));
        }

        int sum = 0;
        for (auto &num: uset) sum += num;

        return sum;
    }

    int part2(vector<string> &presses) {
        unordered_set<int> uset, temp;
        uset.insert(0);

        while (true) {
            unordered_set<int> temp = uset;
            for (string &str: presses) for (auto &num: temp) uset.insert(eval(num, str));
            if (temp == uset) break;
        }

        int sum = 0;
        for (auto &num: uset) sum += num;

        return sum;
    }

};

int main() {
    vector<string> presses;

    string line;
    getline(cin, line);
    
    int n = line.size(), i = 1;

    while (i < n) {
        string temp;
        while (line[i] != ']') temp.push_back(line[i++]);
        presses.push_back(temp);
        i += 3;
    }
    

    Solution obj;
    cout << "Part 1: " << obj.part1(presses) << endl;
    cout << "Part 2: " << obj.part2(presses) << endl;

    return 0;
}
