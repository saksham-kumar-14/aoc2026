#include <bits/stdc++.h>
using namespace std;

static vector<string> read_lines(istream& in) {
    vector<string> lines;
    for (string l; getline(in, l);) lines.push_back(l);
    return lines;
}

static vector<int> bfs(int s, vector<vector<int>>& g) {
    vector<int> d(g.size(), INT_MAX);
    queue<int> q;
    d[s] = 0;
    q.push(s);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int n : g[x]) {
            if (d[n] == INT_MAX) {
                d[n] = d[x] + 1;
                q.push(n);
            }
        }
    }
    return d;
}

static long long part1(const vector<string>& input) {
    set<int> nodes;
    vector<vector<int>> graph(10000);
    for (string s : input) {
        string curr = "";
        int u = -1;
        for (char c : s) {
            if (c == '-') {
                u = stoi(curr);
                curr = "";
                nodes.insert(u);
            } else if (c == ',') {
                int v = stoi(curr);
                curr = "";
                nodes.insert(v);
                graph[u].push_back(v);
                graph[v].push_back(u);
            } else {
                curr += c;
            }
        }
        if (curr != "") {
            int v = stoi(curr);
            curr = "";
            nodes.insert(v);
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
    }

    vector<int> vertices;
    for (int v : nodes) {
        if (graph[v].size() == 2) vertices.push_back(v);
    }
    vector<vector<int>> dists;
    for (int c : vertices) dists.push_back(bfs(c, graph));
    for (int v : nodes) {
        if (dists[0][v] == dists[1][v] && dists[0][v] == dists[2][v] && dists[0][v] == dists[3][v]) {
            return v;
        }
    }
    return 0;
}

static string part2(const vector<string>& input) {
    set<int> nodes;
    vector<vector<int>> graph(10000);
    for (string s : input) {
        string curr = "";
        int u = -1;
        for (char c : s) {
            if (c == '-') {
                u = stoi(curr);
                curr = "";
                nodes.insert(u);
            } else if (c == ',') {
                int v = stoi(curr);
                curr = "";
                nodes.insert(v);
                graph[u].push_back(v);
                graph[v].push_back(u);
            } else {
                curr += c;
            }
        }
        if (curr != "") {
            int v = stoi(curr);
            curr = "";
            nodes.insert(v);
            graph[u].push_back(v);
            graph[v].push_back(u);
        }
    }

    int x1 = 47, y1 = 30, x2 = 29, y2 = 59, x3 = 56, y3 = 35;
    int target = 2026;
    // int x1 = 11, y1 = 20, x2 = 10, y2 = 22, x3 = 12, y3 = 20;
    // int target = 7;

    int n = (int)llround(sqrt((double)nodes.size()));
    vector<int> vertices;
    for (int v : nodes) {
        if (graph[v].size() == 2) vertices.push_back(v);
    }

    int ca = vertices[0], cb = -1;
    vector<int> da = bfs(ca, graph);
    for (int c : vertices) {
        if (c != ca && da[c] == n - 1) {
            cb = c;
            break;
        }
    }
    vector<int> db = bfs(cb, graph);

    auto loc = [&](int v) {
        int i = (da[v] - db[v] + (n - 1)) / 2;
        return pair<int, int>{i, da[v] - i};
    };

    int px[3] = {x1, x2, x3}, py[3] = {y1, y2, y3};
    for (int sw = 0; sw < 2; sw++) {
        for (int sx = -1; sx <= 1; sx += 2) {
            for (int sy = -1; sy <= 1; sy += 2) {
                auto tr = [&](int id) {
                    auto [i, j] = loc(id);
                    int p = sw ? j : i, q = sw ? i : j;
                    return pair<int, int>{sx * p, sy * q};
                };
                int dx = px[0] - tr(1).first, dy = py[0] - tr(1).second;
                if (tr(2).first + dx == px[1] && tr(2).second + dy == py[1] &&
                    tr(3).first + dx == px[2] && tr(3).second + dy == py[2]) {
                    auto t = tr(target);
                    return to_string(t.first + dx) + "," + to_string(t.second + dy);
                }
            }
        }
    }
    return "0,0";
}

int main() {
    auto input = read_lines(cin);
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
}
