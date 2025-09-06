#include <bits/stdc++.h>
using namespace std;

void printVector(const vector<int>& v) {
    for (int x : v) cout << x << " ";
    cout << "\n";
}

void genP(vector<int>& v, int pos) {
    if (pos == v.size()) {
        printVector(v);
        return;
    }
    for (int i = pos; i < v.size(); i++) {
        swap(v[pos], v[i]);
        genP(v, pos + 1);
        swap(v[pos], v[i]);
    }
}

void genC(const vector<int>& v, int k, int start, vector<int>& comb) {
    if (comb.size() == k) {
        printVector(comb);
        return;
    }
    for (int i = start; i < v.size(); i++) {
        comb.push_back(v[i]);
        genC(v, k, i + 1, comb);
        comb.pop_back();
    }
}

int main() {
    vector<int> v = {1, 2, 3};
    genP(v, 0);

    vector<int> comb;
    genC(v, 2, 0, comb);
}
