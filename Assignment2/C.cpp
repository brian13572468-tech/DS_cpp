#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll A    = 131;
const ll MOD1 = 1000000007LL;
const ll MOD2 = 1000000009LL;

vector<ll> prefix1, prefix2;
vector<ll> powA1, powA2;

ll charVal(char c) {
    return c - 'a' + 1;
}

ll subHash1(int l, int r) {
    ll res = (prefix1[r + 1] - prefix1[l] * powA1[r - l + 1]) % MOD1;
    return (res % MOD1 + MOD1) % MOD1;
}

ll subHash2(int l, int r) {
    ll res = (prefix2[r + 1] - prefix2[l] * powA2[r - l + 1]) % MOD2;
    return (res % MOD2 + MOD2) % MOD2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();

    prefix1.assign(n + 1, 0);
    prefix2.assign(n + 1, 0);
    powA1.assign(n + 1, 0);
    powA2.assign(n + 1, 0);

    prefix1[0] = prefix2[0] = 0;
    powA1[0]   = powA2[0]   = 1;

    for (int i = 1; i <= n; ++i) {
        prefix1[i] = (prefix1[i - 1] * A + charVal(s[i - 1])) % MOD1;
        prefix2[i] = (prefix2[i - 1] * A + charVal(s[i - 1])) % MOD2;
        powA1[i] = powA1[i - 1] * A % MOD1;
        powA2[i] = powA2[i - 1] * A % MOD2;
    }

    vector<int> borders;

    for (int L = 1; L < n; ++L) {
        ll preH1 = prefix1[L];
        ll preH2 = prefix2[L];
        ll sufH1 = subHash1(n - L, n - 1);
        ll sufH2 = subHash2(n - L, n - 1);

        if (preH1 == sufH1 && preH2 == sufH2) {
            borders.push_back(L);
        }
    }

    for(auto &x : borders){
        cout << x << " ";
    }
    

    return 0;
}