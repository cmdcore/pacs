#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int64_t P = 31;
const int64_t MOD = 1000000009;

vector<int64_t> build_hash(const string& s) {
    int n = s.size();
    vector<int64_t> h(n + 1);
    for (int i = 0; i < n; i++) {
        h[i + 1] = (h[i] * P + (s[i] - 'a' + 1)) % MOD;
    }
    return h;
}

vector<int64_t> build_pow(int n) {
    vector<int64_t> pw(n + 1);
    pw[0] = 1;
    for (int i = 1; i <= n; i++) pw[i] = (pw[i - 1] * P) % MOD;
    return pw;
}

int64_t get_hash(const vector<int64_t>& h, const vector<int64_t>& pw, int l, int r) {
    int64_t res = (h[r] - h[l] * pw[r - l]) % MOD;
    if (res < 0) res += MOD;
    return res;
}

int main() {
    string s = "abacaba";
    auto h = build_hash(s);
    auto pw = build_pow(s.size());

    cout << "hash(0,3): " << get_hash(h, pw, 0, 4) << "\n";
    cout << "hash(4,7): " << get_hash(h, pw, 4, 7) << "\n";

    if (get_hash(h, pw, 0, 4) == get_hash(h, pw, 4, 7))
        cout << "Подстроки равны\n";
    else
        cout << "Подстроки различаются\n";
}
