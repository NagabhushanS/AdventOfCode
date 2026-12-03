#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <unordered_map>
using namespace std;

vector<vector<char>> readFile() {
    ifstream file("input.txt");

    vector<vector<char>> a;
    
    string nextLine;
    while(getline(file, nextLine)) {
        a.push_back(vector<char>(nextLine.begin(), nextLine.end()));
    }

    return a;
}

int part1(vector<vector<char>> a) {
    int ans = 0;
    int n = a.size();
    int m = a[0].size();
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if (a[i][j] != '#') {
                continue;
            }
            int k = 2;
            while (i+k-1<n && j+k-1<m) {
                if (a[i+k-1][j+k-1] == '#' && a[i+k-1][j] == '#' && a[i][j+k-1] == '#') {
                   ans++;
                }
                k++;
            }
        }
    }
    return ans;
}

int part2(vector<vector<char>> a) {
    int ans = 0;
    int n = a.size();
    int m = a[0].size();
    for(int i=0; i<n; i++) {
        for(int j=0; j<m; j++) {
            if (a[i][j] != '#') {
                continue;
            }
            for(int k=i; k<n; k++) {
                for(int l=j; l<m; l++) {
                    if (a[k][l] != '#') {
                        continue;
                    }
                    if (i==k || j==l) {
                        continue;
                    }
                    int ydiff = l-j;
                    int xdiff = k-i;
                    int p = i+ydiff;
                    int q = j-xdiff;
                    int r = p+xdiff;
                    int s = q+ydiff;
                    if (p>=0 && p<n && q>=0 && q<m && r>=0 && r<n && s>=0 && s<m) {
                        if (a[p][q] == '#' && a[r][s] == '#') {
                            ans++;  
                        }
                    }
                }
            }
        }
    }
    return ans + part1(a);
}

int main() {
    vector<vector<char>> a = readFile();
    int ans1 = part1(a);
    int ans2 = part2(a);

    cout << "ans1: " << ans1 << ", ans2: " << ans2 << endl;
}