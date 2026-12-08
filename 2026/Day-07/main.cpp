// NOT ABLE TO SOLVE



// #include <iostream>
// #include <string>
// #include <vector>
// #include <unordered_set>
// #include <unordered_map>

// using namespace std;

// class Solution {
//   public:
//     void dfs(
//         const string &u,
//         unordered_set<string> &known,
//         unordered_map<string, pair<int, int>> &coords,
//         unordered_map<string, unordered_map<string, pair<int, int>>> &direct,
//         vector<tuple<string, string, string>> &pairs
//     ) {
//         if (known.count("SHOVEL") && known.count("X")) return;

//         auto [x, y] = coords[u];
//         cout << u << " : " << x << ", " << y << endl;
//         for (auto &[v, c]: direct[u]) {
//             if (known.count(v)) continue;
//             auto [dx, dy] = c;

//             known.insert(v);
//             coords[v] = {x + dx, y + dy};
//             dfs(v, known, coords, direct, pairs);
//         }

//         for (auto &[l, m, r]: pairs) {
//             if (u != l && u != m && u != r) continue;
//             bool a = known.count(l), b = known.count(m), c = known.count(r);
//             if (a + b + c == 1 || a + b + c == 3) continue;
            
//             if (a && b) {
//                 auto [x1, y1] = coords[l];
//                 auto [x2, y2] = coords[m];

//                 known.insert(r);
//                 coords[r] = {2 * x2 - x1, 2 * y2 - y1};

//                 dfs(r, known, coords, direct, pairs);
//             } else if (b && c) {
//                 auto [x1, y1] = coords[m];
//                 auto [x2, y2] = coords[r];

//                 known.insert(l);
//                 coords[l] = {2 * x1 - x2, 2 * y1 - y2};

//                 dfs(l, known, coords, direct, pairs);
//             } else {
//                 auto [x1, y1] = coords[l];
//                 auto [x2, y2] = coords[r];

//                 known.insert(m);
//                 coords[m] = {(x1 + x2) / 2, (y1 + y2) / 2};

//                 dfs(m, known, coords, direct, pairs);
//             }
//         }
//     }

//     void eval(
//         unordered_set<string> &known,
//         unordered_map<string, pair<int, int>> &coords,
//         unordered_map<string, unordered_map<string, pair<int, int>>> &direct,
//         vector<tuple<string, string, string>> &pairs
//     ) {
//         for (auto &key: known) dfs(key, known, coords, direct, pairs);
//     }
// };

// int main() {
//     unordered_set<string> known;
//     unordered_map<string, pair<int, int>> coords;
//     unordered_map<string, unordered_map<string, pair<int, int>>> direct;
//     vector<tuple<string, string, string>> pairs;

//     string line;
//     while (getline(cin, line)) {
//         int n = line.size();
//         int i = 0;
//         string key;

//         while (line[i] != ' ') key.push_back(line[i++]);
//         i += 4;

//         if (line[i] == 'a') {
//             i += 3;
//             int x = 0, y = 0;
//             while (line[i] != ',') x = x * 10 + line[i++] - '0';
//             i++;
//             while (i < n) y = y * 10 + line[i++] - '0';

//             known.insert(key);
//             coords[key] = {x, y};
//         } else if (line[i] == 'b') {
//             i += 8;
//             string l, r;
//             while (line[i] != ' ') l.push_back(line[i++]);
//             i += 5;
//             while (i < n) r.push_back(line[i++]);

//             pairs.emplace_back(l, key, r);
//         } else {
//             bool xNeg = false, yNeg = false;
//             int x = 0, y = 0;
//             if (line[i++] == '-') xNeg = true;
//             while (line[i] != ',') x = x * 10 + line[i++] - '0';
//             i++;
//             if (line[i++] == '-') yNeg = true;
//             while (line[i] != ' ') y = y * 10 + line[i++] - '0';
            
//             if (xNeg) x = -x;
//             if (yNeg) y = -y;

//             i += 6;

//             string t;
//             while (i < n) t.push_back(line[i++]);

//             direct[key][t] = {x, y};
//             direct[t][key] = {-x, -y};
//         }
//     }

//     Solution obj;
//     cout << known.size() << endl;

//     obj.eval(known, coords, direct, pairs);

//     cout << known.size() << endl;

//     auto [x1, y1] = coords["SHOVEL"];
//     cout << "Part 1: " << x1 << "," << y1 << endl;

//     auto [x2, y2] = coords["X"];
//     cout << "Part 2: " << x2 << "," << y2 << endl;

//     return 0;
// }
