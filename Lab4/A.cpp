#include <bits/stdc++.h>
using namespace std;

struct DSU{
    vector<int> parent, sz;

    DSU(int n) : parent(n+1), sz(n+1, 1){
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x){
        while(x != parent[x]){
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    bool unite(int n, int p){
        int a = find(n);
        int b = find(p);
        if(a == b) return false;
        if(sz[a] < sz[b]) swap(a,b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }

};

void solve(){
    int n, m;
    cin >> n >> m;
    DSU dsu(n);

    int a, b;
    for(int i = 0; i < m; i++){
        cin >> a >> b;
        dsu.unite(a, b);
    }

    vector<pair<int, int>> new_road;
    for(int i = 2; i <= n; i++){
        if(dsu.unite(1,i)){
            new_road.push_back({1,i});
        }
    }

    cout << new_road.size() << "\n";
    for(auto &x : new_road){
        cout << x.first << " " << x.second << "\n";
    }

}

int main(){
    solve();
    return 0;
}