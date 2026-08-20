#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int n, m;
vector<ll> maxCap;   

void build(int node, int l, int r, const vector<ll> &c) {
    if (l == r) {                 
        maxCap[node] = c[l];
        return;
    }
    int mid = (l + r) / 2;
    build(node * 2, l, mid, c);   
    build(node * 2 + 1, mid + 1, r, c);  
    maxCap[node] = max(maxCap[node * 2], maxCap[node * 2 + 1]);  
}

int assign(int node, int l, int r, ll s) {
    if (maxCap[node] < s) return 0;   

    if (l == r) {                     
        maxCap[node] -= s;            
        return l;                     
    }

    int mid = (l + r) / 2;
    if (maxCap[node * 2] >= s) {
        int idx = assign(node * 2, l, mid, s);
        maxCap[node] = max(maxCap[node * 2], maxCap[node * 2 + 1]);  
        return idx;
    } else {                         
        int idx = assign(node * 2 + 1, mid + 1, r, s);
        maxCap[node] = max(maxCap[node * 2], maxCap[node * 2 + 1]);
        return idx;
    }
}

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    cin >> n >> m;

    vector<ll> c(n + 1);   
    for (int i = 1; i <= n; ++i) cin >> c[i];

    maxCap.assign(4 * (n + 1), 0);   
    build(1, 1, n, c);               

    for (int j = 0; j < m; ++j) {
        ll s;
        cin >> s;
        int idx = assign(1, 1, n, s);   
        cout << idx << " \n"[j == m - 1];
    }

    return 0;
}