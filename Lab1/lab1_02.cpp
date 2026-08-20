#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int n, m;
    cin >> n >> m;
	vector<vector<int>> adj(n);
    
    for(int i = 0; i < m; i++){
    	int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
    	adj[v].push_back(u);
    }
    for(int j = 0; j < n ; j++){
    	sort(adj[j].begin(),adj[j].end());
    }
    for(int i = 0; i < n; i++){
    	cout << i << ":";
        for(int neighbor : adj[i]){
            cout << " " << neighbor;
        }
        cout << "\n";
    }
    
    return 0;
}