#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n, m, q;
    cin >> n >> m >> q;
    
    vector<vector<long long>> sum(n+1, vector<long long>(m+1, 0));
    for(int r = 1; r <= n; r++){
    	for(int c = 1; c <= m; c++){
            long long cell;
            cin >> cell;

            sum[r][c] = cell + sum[r-1][c] + sum[r][c-1] - sum[r-1][c-1];
        }
    }
    
    while(q--){
    	int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;
        
        long long result = sum[r2][c2] - sum[r1-1][c2] - sum[r2][c1-1] + sum[r1-1][c1-1];
        cout << result << "\n";
    }
    
    
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);
	solve();
    return 0;
}