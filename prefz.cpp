#include <bits/stdc++.h>
using namespace std;

vector<int> prefix(const string& s) {
    int n = s.size();
    vector<int> p(n);
    for (int i = 1; i < n; i++) {
        int j = p[i - 1];
        while (j > 0 && s[i] != s[j]) j = p[j - 1];
        if (s[i] == s[j]) j++;
        p[i] = j;
    }
    return p;
}

vector<int> zfunc(const string& s) {
    int n = s.size();
    vector<int> z(n);
    int l = 0, r = 0;
    for (int i = 1; i < n; i++) {
        if (i <= r) z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] - 1 > r) {
            l = i;
            r = i + z[i] - 1;
        }
    }
    return z;
}

vector<int> findKMP(const string& text, const string& pat) {
    string s = pat + "#" + text;
    vector<int> p = prefix(s);
    vector<int> pos;
    int m = pat.size();
    for (int i = 0; i < (int)p.size(); i++) {
        if (p[i] == m) pos.push_back(i - 2 * m);
    }
    return pos;
}

vector<int> findZ(const string& text, const string& pat) {
    string s = pat + "#" + text;
    vector<int> z = zfunc(s);
    vector<int> pos;
    int m = pat.size();
    for (int i = 0; i < (int)z.size(); i++) {
        if (z[i] == m) pos.push_back(i - m - 1);
    }
    return pos;
}

int main() {
    string text = "abacabadabacaba";
    string pat = "aba";

    auto p = prefix(text);
    cout << "prefix:\n";
    for (int x : p) cout << x << " ";
    cout << "\n";

    auto z = zfunc(text);
    cout << "zfunc:\n";
    for (int x : z) cout << x << " ";
    cout << "\n";

    auto pos1 = findKMP(text, pat);
    cout << "KMP:\n";
    for (int x : pos1) cout << x << " ";
    cout << "\n";

    auto pos2 = findZ(text, pat);
    cout << "Z:\n";
    for (int x : pos2) cout << x << " ";
    cout << "\n";
}
