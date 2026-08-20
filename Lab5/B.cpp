#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 多項式雜湊參數：雙雜湊降低碰撞
const ll A    = 131;
const ll MOD1 = 1000000007LL;
const ll MOD2 = 1000000009LL;

int main() {
    ios::sync_with_stdio(false);cin.tie(nullptr);

    string N, H;
    cin >> N >> H;

    int m = N.size();       // needle 長度：只有長度 = m 的子字串才可能是 N 的排列
    int len = H.size();

    // needle 比 haystack 長，不可能有任何符合的子字串
    if (m > len) {
        cout << 0 << "\n";
        return 0;
    }

    // 是不是 N 的排列 <=> 長度為 m 且「每個字母出現次數」和 N 完全相同
    array<int, 26> needCnt{};
    for (char c : N) needCnt[c - 'a']++;

    array<int, 26> winCnt{};   // 目前視窗的字元計數

    auto charVal = [](char c) -> ll { return c - 'a' + 1; };  // 1..26

    // rolling hash 移除最左字元時要乘 A^{m-1}，先算好
    ll powA1 = 1, powA2 = 1;
    for (int i = 0; i < m - 1; ++i) {
        powA1 = powA1 * A % MOD1;
        powA2 = powA2 * A % MOD2;
    }

    // 符合條件（是 N 的排列）的視窗，把它的 hash 丟進 set 去重
    set<pair<ll, ll>> distinctHashes;

    // 先建立第一個視窗 H[0 .. m-1]：同時算字元計數和 hash
    ll h1 = 0, h2 = 0;
    for (int i = 0; i < m; ++i) {
        winCnt[H[i] - 'a']++;
        h1 = (h1 * A + charVal(H[i])) % MOD1;
        h2 = (h2 * A + charVal(H[i])) % MOD2;
    }
    if (winCnt == needCnt) distinctHashes.insert({h1, h2});

    // 滑動視窗：每次移除最左字元、加入最右字元，都是 O(1)
    for (int i = 1; i + m <= len; ++i) {
        char outCh = H[i - 1];       // 要移出視窗的字元
        char inCh  = H[i + m - 1];   // 要移入視窗的字元

        // 更新字元計數
        winCnt[outCh - 'a']--;
        winCnt[inCh - 'a']++;

        // 更新 rolling hash：移除最左字元 -> 左移一位 -> 加入最右字元
        h1 = ((h1 - charVal(outCh) * powA1 % MOD1) % MOD1 + MOD1) % MOD1;
        h1 = (h1 * A + charVal(inCh)) % MOD1;
        h2 = ((h2 - charVal(outCh) * powA2 % MOD2) % MOD2 + MOD2) % MOD2;
        h2 = (h2 * A + charVal(inCh)) % MOD2;

        if (winCnt == needCnt) distinctHashes.insert({h1, h2});
    }

    // 不同的 hash 個數 = 有出現在 H 裡的 N 的相異排列數量
    cout << distinctHashes.size() << "\n";
    return 0;
}