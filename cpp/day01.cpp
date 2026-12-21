
#include <bits/stdc++.h>
#include <cstdlib>
using namespace std;

static vector<string> read_lines(istream& in) {
    vector<string> lines;
    for (string l; getline(in, l);) lines.push_back(l);
    return lines;
}

static long long part1(const vector<string>& input) {
    set<long long> se;
    map<long long, long long>freq;
    for(string x: input){
        long long element = stoi(x);
        ++freq[element];
        se.insert(element);
    }
    vector<pair<long long, long long>> count;
    for(long long v: se){
        count.push_back({freq[v], v});
    }
    sort(count.rbegin(), count.rend());
    long long ans = count[0].second * count[1].second * count[2].second;
    return ans;
}

static long long part2(const vector<string>& input) {
    set<long long> se;
    map<long long, long long>freq;
    for(string x: input){
        long long element = stoi(x);
        ++freq[element];
        se.insert(element);
    }
    vector<pair<long long, long long>> count;
    for(long long v: se){
        count.push_back({freq[v], v});
    }
    sort(count.begin(), count.end());
    long long ans = count[0].second * count[1].second * count[2].second;
    return ans;
}

int main() {
    auto input = read_lines(cin);
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
}
