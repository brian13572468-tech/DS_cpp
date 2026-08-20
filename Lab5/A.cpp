#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 多項式雜湊參數：base A 要大於字母表大小 (26)；用兩個大質數做「雙雜湊」降低碰撞
const ll A = 131;
const ll MOD1 = 1000000007LL;
const ll MOD2 = 1000000009LL;

int main() {
    ios::sync_with_stdio(false);cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    // 串接時會用到 A^{L_j}，最長字串長度 5000，先把次方預先算好
    const int MAXLEN = 5005;
    vector<ll> powA1(MAXLEN), powA2(MAXLEN);
    powA1[0] = powA2[0] = 1;
    for (int i = 1; i < MAXLEN; ++i) {
        powA1[i] = powA1[i - 1] * A % MOD1;
        powA2[i] = powA2[i - 1] * A % MOD2;
    }

    // 每個字串只保存：兩個 hash 值 + 長度（不需要保存原字串本身）
    vector<ll>  h1(n + 1), h2(n + 1);
    vector<int> len(n + 1);

    auto charVal = [](char c) -> ll { return c - 'a' + 1; };
    //     ↑名字    ↑捕獲 ↑參數    ↑回傳型別  ↑函式body
    // 把字元映射成 1..26（講義提醒：字元值不能為 0，否則 "a"、"aa" 會撞）

    // 計算一個字串的多項式雜湊
    auto computeHash = [&](const string &s, ll &r1, ll &r2) {
        r1 = r2 = 0;
        for (char c : s) {
            r1 = (r1 * A + charVal(c)) % MOD1;
            r2 = (r2 * A + charVal(c)) % MOD2;
        }
    };

    for (int i = 1; i <= n; ++i) {
        string s;
        cin >> s;
        computeHash(s, h1[i], h2[i]);
        len[i] = s.size();
    }

    while (q--) {
        char op;
        int i, j;
        cin >> op >> i >> j;

        if (op == 'E') {
            // 相同 <=> 長度相同 且 兩個 hash 都相同
            bool same = (len[i] == len[j] && h1[i] == h1[j] && h2[i] == h2[j]);
            cout << (same ? 'Y' : 'N') << "\n";
        } else {  // op == 'C'：s_i = s_i + s_j
            // 講義串接公式：f(s_i + s_j) = f(s_i) * A^{L_j} + f(s_j)  (mod B)
            h1[i] = (h1[i] * powA1[len[j]] + h1[j]) % MOD1;
            h2[i] = (h2[i] * powA2[len[j]] + h2[j]) % MOD2;
            len[i] += len[j];
        }
    }

    return 0;
}