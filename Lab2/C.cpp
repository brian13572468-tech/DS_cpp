#include <bits/stdc++.h>
using namespace std;

void solve(){
	int n;
    cin >> n;
    
    map<int, int> mp;
    
    char op;
    int x;
    while(n--){
    	cin >> op >> x;
        if(op == 'I'){
        	++mp[x];
            cout << mp.size() << "\n";
        }else if(op == 'D'){
            auto it = mp.find(x);
        	if(it != mp.end()){
            	--mp[x];
                
                if(mp[x] == 0){
                	mp.erase(x);
                }
            }
            cout << mp.size() << "\n";
        }else if(op == 'C'){
            auto it = mp.find(x);
            if(it == mp.end()){
            	cout << "0\n";
            }else{
            	cout << mp[x] << "\n";
            }
        }else if(op == 'L'){
        	auto it = mp.lower_bound(x);
            if(it == mp.end()){
            	cout << "-1\n";
            }else{
            	cout << it->first << "\n";
            }
        }else if(op == 'U'){
        	auto it = mp.upper_bound(x);
            if(it == mp.end()){
            	cout << "-1\n";
            }else{
            	cout << it->first << "\n";
            }
        }else{
        	cout << "error\n";
        }
    }
    
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);
    solve();
	return 0;
}