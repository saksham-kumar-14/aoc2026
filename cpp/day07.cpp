#include <bits/stdc++.h>
using namespace std;

static vector<string> read_lines(istream& in) {
    vector<string> lines;
    for (string l; getline(in, l);) lines.push_back(l);
    return lines;
}

// type 1 : A is at 10606,13707
// type 2 : B is +17,-161 from A
// type 3 : D is between E and B
struct infoType{
    int type;
    pair<int,int> coord;
    pair<int,int> dCoord;
    string var;
    string var1;
    string var2;
};

static pair<int,int> getCoord(string curr){
    stringstream ss(curr);
    int x, y;
    char comma;
    if(ss >> x >> comma >> y){
        return {x, y};
    }
    return {0, 0};
}

static infoType process(const string& s){
    int type;
    pair<int,int> coord, dCoord;
    string var, var1, var2;
    istringstream iss(s);
    string curr;
    string prev = "-1";
    while(iss >> curr){
        if(prev == "-1"){
            var = curr;
        }else if(prev == "is" and curr != "at" and curr != "between"){
            type = 2;
            dCoord = getCoord(curr);
        }else if(prev == "from"){
            var1 = curr;
        }else if(prev == "at"){
            type = 1;
            coord = getCoord(curr);
        }else if(prev == "between"){
            type = 3;
            var1 = curr;
        }else if(prev == "and"){
            var2 = curr;
        }

        prev = curr;
    }
    return infoType{type, coord, dCoord, var, var1, var2};
}

static pair<int,int> dfs(string var, map<string, pair<int,int>> &coord, map<string, infoType> &coordInfo, set<string>& vars){
    if(coord.find(var) != coord.end()){
        return coord[var];
    }
    infoType it = coordInfo[var];
    if(it.type == 1){
        return it.coord;
    }else if(it.type == 2){
        int dx = it.dCoord.first, dy = it.dCoord.second;
        auto [x, y] = dfs(it.var1, coord, coordInfo, vars);
        return {x + dx, y + dy};
    }
    auto [x1, y1] = dfs(it.var1, coord, coordInfo, vars);
    auto [x2, y2] = dfs(it.var2, coord, coordInfo, vars);
    return coord[var] = { (x1 + x2) / 2,  (y1 + y2) / 2 };
}

static string part1(const vector<string>& input) {
    set<string> vars;
    map<string, pair<int,int>> coord;
    map<string, infoType> coordInfo;
    for(string s : input){
        infoType it = process(s);
        vars.insert(it.var);
        coordInfo[it.var] = it;
    }

    pair<int,int> ans = dfs("SHOVEL", coord, coordInfo, vars);
    return to_string(ans.first) + "," + to_string((ans.second));
}

static pair<string, pair<int,int>> findRoot(map<string, pair<string, pair<int,int>>> &parent, string name){
    int x = 0, y = 0;
    while(parent.count(name)){
        x += parent[name].second.first;
        y += parent[name].second.second;
        name = parent[name].first;
    }
    return {name, {x, y}};
}

// root a = root b + (x, y)
static bool join(map<string, pair<string, pair<int,int>>> &parent, string a, string b, int x, int y){
    if(a == b) return false;
    if(a == "@"){
        swap(a, b);
        x = -x;
        y = -y;
    }
    parent[a] = {b, {x, y}};
    return true;
}

// 2*c - a - b = (x, y)
struct midType{
    string c, a, b;
    int x, y;
};

static midType toRoots(const infoType &it, map<string, pair<string, pair<int,int>>> &parent){
    auto [c, oc] = findRoot(parent, it.var);
    auto [a, oa] = findRoot(parent, it.var1);
    auto [b, ob] = findRoot(parent, it.var2);
    return {c, a, b, oa.first + ob.first - 2 * oc.first, oa.second + ob.second - 2 * oc.second};
}

static string part2(const vector<string>& input) {
    map<string, pair<string, pair<int,int>>> parent;
    vector<infoType> mids;

    for(string s : input){
        infoType it = process(s);
        if(it.var.empty()) continue;
        if(it.type == 3){
            mids.push_back(it);
            continue;
        }
        auto [v, ov] = findRoot(parent, it.var);
        if(it.type == 1){
            join(parent, v, "@", it.coord.first - ov.first, it.coord.second - ov.second);
        }else{
            auto [u, ou] = findRoot(parent, it.var1);
            join(parent, v, u, ou.first + it.dCoord.first - ov.first, ou.second + it.dCoord.second - ov.second);
        }
    }

    bool changed = true;
    while(changed){
        changed = false;
        for(size_t i = 0; i < mids.size(); i++){
            midType p = toRoots(mids[i], parent);
            if(p.a == p.b){
                if(join(parent, p.c, p.a, p.x / 2, p.y / 2)) changed = true;
            }else if(p.c == p.a){
                if(join(parent, p.c, p.b, p.x, p.y)) changed = true;
            }else if(p.c == p.b){
                if(join(parent, p.c, p.a, p.x, p.y)) changed = true;
            }

            for(size_t j = i + 1; j < mids.size(); j++){
                p = toRoots(mids[i], parent);
                midType q = toRoots(mids[j], parent);
                if((p.a == q.a and p.b == q.b) or (p.a == q.b and p.b == q.a)){
                    // same ends
                    if(join(parent, p.c, q.c, (p.x - q.x) / 2, (p.y - q.y) / 2)) changed = true;
                }else if(p.c == q.c){
                    // same middle and one shared end
                    string one, two;
                    if(p.a == q.a) one = p.b,two = q.b;
                    else if(p.a == q.b) one = p.b, two = q.a;
                    else if(p.b == q.a) one = p.a, two = q.b;
                    else if(p.b == q.b) one = p.a, two = q.a;
                    else continue;
                    if(join(parent, one, two, q.x - p.x, q.y - p.y)) changed = true;
                }
            }
        }
    }

    auto [root, off] = findRoot(parent, "X");
    return to_string(off.first) + "," + to_string(off.second);
}

int main() {
    auto input = read_lines(cin);
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
}
