#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> parent, sz;

    DSU(int n) : parent(n), sz(n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (x != parent[x]) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string s;
    cin >> n >> s;

    DSU dsu(26);   

    for (int i = 0; i < n / 2; ++i) {
        int a = s[i] - 'a';           
        int b = s[n - 1 - i] - 'a';   
        if (a != b) {
            dsu.unite(a, b);   
        }
    }

    vector<bool> involved(26, false);
    for (int i = 0; i < n / 2; ++i) {
        int a = s[i] - 'a';
        int b = s[n - 1 - i] - 'a';
        if (a != b) {
            involved[a] = true;
            involved[b] = true;
        }
    }

    vector<int> groupSize(26, 0);
    for (int c = 0; c < 26; ++c) {
        if (involved[c]) {
            groupSize[dsu.find(c)]++;
        }
    }

    int ans = 0;
    for (int c = 0; c < 26; ++c) {
        if (groupSize[c] > 0) {
            ans += groupSize[c] - 1;   
        }
    }

    cout << ans << "\n";
    return 0;
}