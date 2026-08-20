#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Query{
    int id, l, r;
};

vector<int> a, tree, next_pos, marker;

void solve(){
    int n, q;
    cin >> n >> q;

    a.resize(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }

    next_pos.assign(n, -1);
    map<int, int> last_seen;
    for(int i = n; i >= 0; i--){
        if(last_seen.count(a[i])){
            next_pos[i] = last_seen[a[i]];
        }
        last_seen[a[i]] = i;
    }

    marker.assign(n, 0);
    map<int, bool> visited;
    for(int i = 0; i < n; i++){
        if(!visited[a[i]]){
            marker[i] = 1;
            visited[a[i]] = true;
        }
    }




}

int main(){
    ios_base::sync_with_stdio(false);cin.tie(NULL);
    solve();
    return 0;
}