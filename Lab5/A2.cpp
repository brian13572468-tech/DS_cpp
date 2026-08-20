#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 設成全域常數，這樣底下的函式都能直接看到
const ll A   = 131;
const ll MOD = 1000000007LL;

// 傳統函式：字元轉 1..26
ll charVal(char c) {
    return c - 'a' + 1;
}

// 傳統函式：算一個字串的 hash，直接 return 出來（單 mod 只有一個值，可以用 return）
ll computeHash(const string &s) {
    ll h = 0;
    for (char c : s) {
        h = (h * A + charVal(c)) % MOD;
    }
    return h;
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // 次方表也只需要一份
    const int MAXLEN = 5005;
    vector<ll> powA(MAXLEN);
    powA[0] = 1;
    for (int i = 1; i < MAXLEN; ++i) {
        powA[i] = powA[i - 1] * A % MOD;
    }

    // 每個字串只留一個 hash + 長度
    vector<ll>  h(n + 1);
    vector<int> len(n + 1);

    for (int i = 1; i <= n; ++i) {
        string s;
        cin >> s;
        h[i] = computeHash(s);   // 直接接 return 值
        len[i] = s.size();
    }

    while (q--) {
        char op;
        int i, j;
        cin >> op >> i >> j;

        if (op == 'E') {
            bool same = (len[i] == len[j] && h[i] == h[j]);
            cout << (same ? 'Y' : 'N') << "\n";
        } else {  // 'C'：s_i = s_i + s_j
            h[i] = (h[i] * powA[len[j]] + h[j]) % MOD;
            len[i] += len[j];
        }
    }

    return 0;
}