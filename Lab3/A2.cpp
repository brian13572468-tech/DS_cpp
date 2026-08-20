#include <bits/stdc++.h>
using namespace std;

struct Query {
    int id, l, r;
};

int n, q;
vector<int> a, marker, next_pos, tree;

void build(int l, int r, int treeIdx) {
    if (l == r) {
        tree[treeIdx] = marker[l];  
        return;
    }
    int mid = (l + r) / 2;
    build(l, mid, 2 * treeIdx);           
    build(mid + 1, r, 2 * treeIdx + 1);  
    tree[treeIdx] = tree[2 * treeIdx] + tree[2 * treeIdx + 1]; 
}

void update(int l, int r, int idx, int val, int treeIdx) {
    if (l == r) {
        tree[treeIdx] = val; 
        return;
    }
    int mid = (l + r) / 2;
    if (idx <= mid) update(l, mid, idx, val, 2 * treeIdx);     
    else            update(mid + 1, r, idx, val, 2 * treeIdx + 1); 
    
    tree[treeIdx] = tree[2 * treeIdx] + tree[2 * treeIdx + 1]; 
}

int query(int l, int r, int ql, int qr, int treeIdx) {
    if (ql > r || qr < l) return 0;        
    if (ql <= l && r <= qr) return tree[treeIdx]; 
    int mid = (l + r) / 2;
    return query(l, mid, ql, qr, 2 * treeIdx) + query(mid + 1, r, ql, qr, 2 * treeIdx + 1); 
}

bool cmp(const Query &a, const Query &b){
    return a.l < b.l;
}

void solve(){
    cin >> n >> q;

    a.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    next_pos.assign(n, -1);
    map<int, int> last_seen; 

    for (int i = n - 1; i >= 0; i--) {
        if (last_seen.count(a[i])) {
            next_pos[i] = last_seen[a[i]];  
        }
        last_seen[a[i]] = i;  
    }

    marker.assign(n, 0);
    map<int, bool> visited;

    for (int i = 0; i < n; i++) {
        if (!visited[a[i]]) {
            marker[i] = 1;  
            visited[a[i]] = true;
        }
    }

    vector<Query> queries(q);
    for (int i = 0; i < q; i++) {
        queries[i].id = i;
        cin >> queries[i].l >> queries[i].r;
        queries[i].l--;   
        queries[i].r--;
    }

    sort(queries.begin(), queries.end(), cmp);

    tree.resize(4 * n, 0);
    build(0, n - 1, 1); 

    vector<int> ans(q);
    int query_idx = 0;

    for (int L = 0; L < n; L++) {
        while (query_idx < q && queries[query_idx].l == L) {
            ans[queries[query_idx].id] = query(0, n - 1, L, queries[query_idx].r, 1);  
            query_idx++;
        }
 
        update(0, n - 1, L, 0, 1); 
        if (next_pos[L] != -1) {
            update(0, n - 1, next_pos[L], 1, 1); 
        }
    }

    for (int i = 0; i < q; i++) {
        cout << ans[i] << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    solve();
    return 0;
}