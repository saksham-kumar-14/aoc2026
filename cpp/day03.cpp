#include <bits/stdc++.h>
#include <sys/types.h>
using namespace std;

static vector<string> read_lines(istream& in) {
    vector<string> lines;
    for (string l; getline(in, l);) lines.push_back(l);
    return lines;
}

static long long part1(const vector<string>& input) {
    int ans = 0;
    int n = input.size(), m = input[0].size();
    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            if(input[i][j] != '#') continue;
            for(int k = 1; i + k < n and j + k < m; ++k){
                if(input[i + k][j + k] == '#' and input[i + k][j] == '#' and input[i][j + k] == '#') ++ans;
            }
        }
    }
    return ans;
}

int dis(int x1, int y1, int x2, int y2){
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

static long long part2(const vector<string>& input) {
    vector<pair<int,int>> x;
    int ans = 0;
    int n = input.size(), m = input[0].size();
    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            if(input[i][j] == '#') x.push_back({i, j});
        }
    }
    int sz = x.size();
    map<int,vector<pair<pair<int,int>, pair<int,int>>>> l;
    set<int> lse;
    for(int i = 0; i < sz; ++i){
        for(int j = i + 1; j < sz; ++j){
            int x1 = x[i].first, y1 = x[i].second;
            int x2 = x[j].first, y2 = x[j].second;
            int len = dis(x1, y1, x2, y2);
            l[len].push_back({{x1, y1}, {x2, y2}});
            lse.insert(len);
        }
    }
    for(int len : lse){
        vector<pair<pair<int,int>, pair<int,int>>> temp = l[len];
        int sz = temp.size();
        for(int i = 0; i < sz; ++i){
            for(int j = i + 1; j < sz; ++j){
                int x1 = temp[i].first.first, y1 = temp[i].first.second, x2 = temp[i].second.first, y2 = temp[i].second.second;
                int x3 = temp[j].first.first, y3 = temp[j].first.second, x4 = temp[j].second.first, y4 = temp[j].second.second;
                int l1 = dis(x1, y1, x3, y3), l2 = dis(x1, y1, x4, y4);
                int l3 = dis(x2, y2, x3, y3), l4 = dis(x2, y2, x4, y4);
                if(l1 == l2 and l2 == l3 and l3 == l4 and len > l1){
                    ++ans;
                }
            }
        }
    }
    return ans;
}

int main() {
    auto input = read_lines(cin);
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
}
