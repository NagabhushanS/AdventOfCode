#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <unordered_map>
using namespace std;

string readFile() {
    ifstream file("input.txt");

    string nextLine;
    getline(file, nextLine);

    return nextLine;
}

int part1(string s) {
    unordered_map<char, int> m = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };

    int ans = m[s[0]];

    for(int i=1; i<s.size(); i++) {
        char prev = s[i-1];
        if (m[s[i]]>m[prev]) {
            ans += m[s[i]]-m[prev];
        } else {
            ans += m[s[i]]+6-m[prev];
        }
    }
    return ans;
}

int part2(string s) {
    vector<pair<char, int>> pos = {
        {'r', 0},
        {'v', 1},
        {'b', 2},
        {'g', 3},
        {'y', 4},
        {'o', 5},
    };
    unordered_map<char, int> freq = {
        {'r', 0},
        {'o', 0},
        {'y', 0},
        {'g', 0},
        {'b', 0},
        {'v', 0},
    };
    for(int i=0; i<s.size(); i++) {
        freq[s[i]]++;
    }

    char prev = -1;
    char prevPos = -1;
    int ans = 0;

    for(const auto& [c, p]: pos) {
        if (freq[c]==0) {
            continue;
        }
        ans += prev==-1?6:6-abs(p-prevPos);
        ans += (freq[c]-1)*6;
        prev = c;
        prevPos = p;
    }
    return ans;
}

int main() {
    string s = readFile();
    int ans1 = part1(s);
    int ans2 = part2(s);

    cout << "ans1: " << ans1 << ", ans2: " << ans2 << endl;
}