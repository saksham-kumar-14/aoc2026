#include <bits/stdc++.h>
using namespace std;

static vector<string> read_lines(istream& in) {
    vector<string> lines;
    for (string l; getline(in, l);) lines.push_back(l);
    return lines;
}

static long long part1(const vector<string>& input) {
    long long ans = 0;
    for(string s : input){
        int len = s.length();
        int curr = len;
        for(int sz = len; sz >= 1; --sz){
            string ref = "";
            bool flg = true;
            for(int i = 0; i < sz; ++i) ref += s[i];
            for(int i = sz; i < len; i += sz){
                for(int j = i; j < min(len, i + sz); ++j){
                    if(s[j] == '?') continue;

                    if(ref[j - i] == '?'){
                        ref[j - i] = s[j];
                    }else if(s[j] != ref[j - i]){
                        flg = false;
                        break;
                    }
                }
            }
            if(flg) curr = sz;
        }
        ans += curr;
    }
    return ans;
}

static long long part2(const vector<string>& input) {
    string s = "";
    for(string x : input) s += x;
    int len = s.length();
    long long ans = len;
    for(int sz = len; sz >= 1; --sz){
        string ref = "";
        bool flg = true;
        for(int i = 0; i < sz; ++i) ref += s[i];
        for(int i = sz; i < len; i += sz){
            for(int j = i; j < min(len, i + sz); ++j){
                if(s[j] == '?') continue;

                if(ref[j - i] == '?'){
                    ref[j - i] = s[j];
                }else if(s[j] != ref[j - i]){
                    flg = false;
                    break;
                }
            }
        }
        if(flg) ans = sz;
    }
    return ans;
}

int main() {
    auto input = read_lines(cin);
    cout << "part 1: " << part1(input) << '\n';
    cout << "part 2: " << part2(input) << '\n';
}
