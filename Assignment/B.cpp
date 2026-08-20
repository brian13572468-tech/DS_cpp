#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n, k, q;
    cin >> n >> k >> q;
    
    vector<int> diff(n+2);
    for(int i = 0; i < k; i++){
    	int li, ri;
        cin >> li >> ri;
        
        diff[li] += 1;
        diff[ri + 1] -= 1;
    }
    
    vector<long long> sum(n+1, 0);
    int current_paint = 0;
    for(int i = 1; i <= n; i++){
    	current_paint += diff[i];
        
        int dead_end = 0;
        if(current_paint == 0){
            dead_end = 1;
        }
        sum[i] = sum[i-1] + dead_end;
    }
    
    while(q--){
    	int lq, rq;
        cin >> lq >> rq;
        
        int result = sum[rq] - sum[lq-1];
        cout << result << "\n";
    }
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);
	solve();
    return 0;
}