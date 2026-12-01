#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
#include <unordered_map>
using namespace std;

vector<int> readFile() {
    vector<int> a;
    
    string nextLine;
    ifstream file("input.txt");

    while (getline(file, nextLine)) {
        int nextInt = stoi(nextLine);
        a.push_back(nextInt);
    }

    return a;
}

int main() {
    vector<int> v = readFile();

    unordered_map<int, int> m;

    for(int i=0; i<v.size(); i++) {
        if (m.find(v[i])!=m.end()) {
            m[v[i]]++;
        } else {
            m[v[i]] = 1;
        }
    }

    // part 1
    // int maxFreq1 = 0;
    // int maxFreq2 = 0;
    // int maxFreq3 = 0;
    // int maxInt1 = -1;
    // int maxInt2 = -1;
    // int maxInt3 = -1;

    // for (const auto& [id, freq]: m) {
    //     if (freq>=maxFreq1) {
    //         maxInt3 = maxInt2;
    //         maxFreq3 = maxFreq2;
    //         maxInt2 = maxInt1;
    //         maxFreq2 = maxFreq1;
    //         maxFreq1 = freq;
    //         maxInt1 = id;
    //     } else if (freq>=maxFreq2) {
    //         maxInt3 = maxInt2;
    //         maxFreq3 = maxFreq2;
    //         maxFreq2 = freq;
    //         maxInt2 = id;
    //     } else if (freq>=maxFreq3) {
    //         maxFreq3 = freq;
    //         maxInt3 = id;
    //     }
    // }

    // cout << "Answer: " << 1LL*maxInt1*maxInt2*maxInt3 << endl;

    int minFreq1 = (int)1e9;
    int minFreq2 = (int)1e9;
    int minFreq3 = (int)1e9;
    int minInt1 = -1;
    int minInt2 = -1;
    int minInt3 = -1;

    for (const auto& [id, freq]: m) {
        if (freq<=minFreq1) {
            minInt3 = minInt2;
            minFreq3 = minFreq2;
            minInt2 = minInt1;
            minFreq2 = minFreq1;
            minFreq1 = freq;
            minInt1 = id;
        } else if (freq<=minFreq2) {
            minInt3 = minInt2;
            minFreq3 = minFreq2;
            minFreq2 = freq;
            minInt2 = id;
        } else if (freq<=minFreq3) {
            minFreq3 = freq;
            minInt3 = id;
        }
    }

    cout << "Answer: " << 1LL*minInt1*minInt2*minInt3 << endl;
}