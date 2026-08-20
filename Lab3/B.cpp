#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, q;
vector<int> a;
vector<vector<int>> tree; 

void build(int l, int r, int treeIdx) {
    if (l == r) {
        tree[treeIdx] = {a[l]};
        return;
    }

    int mid = (l + r) / 2;
    build(l, mid, 2 * treeIdx);         
    build(mid + 1, r, 2 * treeIdx + 1); 

    tree[treeIdx].resize(tree[2 * treeIdx].size() + tree[2 * treeIdx + 1].size());

    merge(tree[2 * treeIdx].begin(), tree[2 * treeIdx].end(),
          tree[2 * treeIdx + 1].begin(), tree[2 * treeIdx + 1].end(),
          tree[treeIdx].begin());
}

int query(int l, int r, int ql, int qr, int x, int treeIdx) {
    if (ql > r || qr < l) {
        return 0;
    }

    if (ql <= l && r <= qr) {
        auto it = lower_bound(tree[treeIdx].begin(), tree[treeIdx].end(), x);
        return it - tree[treeIdx].begin(); 
    }

    int mid = (l + r) / 2;
    return query(l, mid, ql, qr, x, 2 * treeIdx) +
           query(mid + 1, r, ql, qr, x, 2 * treeIdx + 1);
}

void solve(){
    cin >> n >> q;
    a.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    tree.resize(4 * n);
    build(0, n - 1, 1);

    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;

        cout << query(0, n - 1, l, r, x, 1) << "\n";
    }
}
int main() {
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    solve();
    return 0;
}