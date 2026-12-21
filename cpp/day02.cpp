#include <bits/stdc++.h>
using namespace std;

static vector<string> read_lines(istream& in) {
    vector<string> lines;
    for (string l; getline(in, l);) lines.push_back(l);
    return lines;
}

static long long part1(const vector<string>& input) {
    vector<int> rank(26);
    rank['r' - 'a'] = 1;
    rank['o' - 'a'] = 2;
    rank['y' - 'a'] = 3;
    rank['g' - 'a'] = 4;
    rank['b' - 'a'] = 5;
    rank['v' - 'a'] = 6;
    long long dis = 0;
    int curr = 1;
    for(char x : input[0]){
        int nxt = rank[x - 'a'];
        if(curr == nxt) dis += 6;
        else dis += (6 + nxt - curr) % 6;
        curr = nxt;
    }
    return dis;
}

static long long part2(const vector<string>& input) {
    vector<int> cnt(26);
    vector<int> rank(26);
    rank['r' - 'a'] = 1;
    rank['o' - 'a'] = 2;
    rank['y' - 'a'] = 3;
    rank['g' - 'a'] = 4;
    rank['b' - 'a'] = 5;
    rank['v' - 'a'] = 6;
    long long dis = 0;
    for(int x : input[0]) ++cnt[x - 'a'];
    string s = "roygbv";
    int curr = 1;
    dis += cnt['r' - 'a'] * 6;
    for(int i = 5; i >= 1; --i){
        if(cnt[s[i] - 'a'] > 0){
            int nxt = rank[s[i] - 'a'];
            dis += (6 + nxt - curr) % 6;
            dis += 6 * (cnt[s[i] - 'a'] - 1);
            curr = nxt;
        }
    }
    return dis;
}

int main() {
    auto input = read_lines(cin);
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
}
