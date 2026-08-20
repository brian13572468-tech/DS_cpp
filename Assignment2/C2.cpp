#include <bits/stdc++.h>
using namespace std;
using ll = long long;

const ll A   = 131;
const ll MOD = 1000000007LL;

vector<ll> prefixHash;   
vector<ll> powA;         
string s;                

ll charVal(char c) {
    return c - 'a' + 1;
}

ll subHash(int l, int r) {
    ll res = (prefixHash[r + 1] - prefixHash[l] * powA[r - l + 1]) % MOD;
    return (res % MOD + MOD) % MOD;  
}

bool realEqual(int L, int n) {
    for (int k = 0; k < L; ++k) {
        if (s[k] != s[n - L + k]) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> s;
    int n = s.size();

    prefixHash.assign(n + 1, 0);
    powA.assign(n + 1, 0);
    prefixHash[0] = 0;
    powA[0] = 1;
    for (int i = 1; i <= n; ++i) {
        prefixHash[i] = (prefixHash[i - 1] * A + charVal(s[i - 1])) % MOD;
        powA[i] = powA[i - 1] * A % MOD;
    }

    vector<int> borders;

    for (int L = 1; L < n; ++L) {   
        ll preH = prefixHash[L];            
        ll sufH = subHash(n - L, n - 1);    

        if (preH == sufH && realEqual(L, n)) {
            borders.push_back(L);
        }
    }

    for (int i = 0; i < (int)borders.size(); ++i) {
        cout << borders[i];
        if (i + 1 < (int)borders.size()) cout << " ";
    }
    cout << "\n";

    return 0;
}