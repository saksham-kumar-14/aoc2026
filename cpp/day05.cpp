#include <bits/stdc++.h>
#include <string>
using namespace std;

static vector<string> read_lines(istream& in) {
    vector<string> lines;
    for (string l; getline(in, l);) lines.push_back(l);
    return lines;
}

int op(int curr, string s){
    if(s[1] == '*'){
        return curr * (s[2] - '0');
    }else if(s[1] == '/'){
        return curr / (s[2] - '0');
    }else if(s[1] == 'o'){
        int oct = 0;
        int v = 1;
        while(curr != 0){
            int rem = curr % 8;
            oct += rem * v;
            curr /= 8;
            v *= 10;
        }
        return oct;
    }else if(s[1] == 'b'){
        return curr / 10;
    }

    if(s[2] == ']'){
        return curr * 10 + (s[1] - '0');
    }else{
        int old = s[1], neww = s[4];
        string scurr = to_string(curr);
        int nscurr = scurr.length();
        for(int i = 0; i < nscurr; ++i){
            if(scurr[i] == old) scurr[i] = neww;
        }
        return stoi(scurr);
    }
}

static long long part1(const vector<string>& input) {
    istringstream iss(input[0]);
    vector<string>bts;
    string word;
    while(iss >> word){
        bts.push_back(word);
    }
    int ans = 0;
    int nbts = bts.size();
    for(int n = 1; n < 1000; ++n){
        bool flg = false;
        for(int i = 0; i < nbts; ++i){
            for(int j = 0; j < nbts; ++j){
                for(int k = 0; k < nbts; ++k){
                    int curr = 0;
                    curr = op(curr, bts[i]);
                    if(curr == n){
                        ans += curr;
                        flg = true;
                        break;
                    }
                    curr = op(curr, bts[j]);
                    if(curr == n){
                        ans += curr;
                        flg = true;
                        break;
                    }
                    curr = op(curr, bts[k]);
                    if(curr == n){
                        ans += curr;
                        flg = true;
                        break;
                    }
                }
                if(flg) break;
            }
            if(flg) break;
        }
    }
    return ans;
}

static long long part2(const vector<string>& input) {
    istringstream iss(input[0]);
    vector<string>bts;
    string word;
    while(iss >> word){
        bts.push_back(word);
    }
    int ans = 0;
    int nbts = bts.size();
    vector<int> dp(10000);
    dp[0]=1;
    set<int> se;
    se.insert(0);
    while(se.size()){
        set<int> nse;
        for(int v : se){
            for(auto bt: bts){
                int nv = op(v, bt);
                if(nv < 10000 and !dp[nv]) dp[nv] = 1, nse.insert(nv);
            }
        }
        swap(nse, se);
    }
    for(int i = 1; i < 10000; ++i) if(dp[i]) ans += i;
    return ans;
}

int main() {
    auto input = read_lines(cin);
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
}
