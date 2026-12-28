#include <bits/stdc++.h>
#include <string>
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

static string part2(const vector<string>& input) {
    return "";
}

int main() {
    auto input = read_lines(cin);
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
}
