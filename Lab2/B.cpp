#include <bits/stdc++.h>
using namespace std;

void solve(){
	int n, L;
    cin >> n >> L;
    
    int p, index;
    vector<int> cuts(n);
    for(int i = 0; i < n; ++i){
    	cin >> p >> index;
        cuts[index - 1] = p; 
    }
    
    set<int> s;
    s.insert(0);
    s.insert(L);
    long long cost = 0;
    for(const auto &x : cuts){
    	auto it = s.lower_bound(x);
        int right_bound = *it;
        int left_bound = *(--it);
        
        cost += (right_bound - left_bound);
        s.insert(x);
    }
    cout << cost;
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);
    solve();
	return 0;
}