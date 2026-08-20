#include <bits/stdc++.h>
using namespace std;

void solve(auto& mp) {
    string op;
    cin >> op;
    
    if(op == "ADD"){
    	string cat;
        int price;
        cin >> cat >> price;
        mp[cat].insert(price);      
    }else if(op == "CHECK"){
        string cat;
        cin >> cat;
    	if(!mp[cat].empty()){
        	cout << mp[cat].size() << " " << *(mp[cat].begin()) << " " << *(mp[cat].rbegin()) << "\n";
        }else{
        	cout << "0 -1 -1\n";
        }
    }else if(op == "BUY"){
        string cat;
        int price;
        cin >> cat >> price; 
        if(!mp[cat].empty()){
        	auto it = mp[cat].upper_bound(price);
            if(it == mp[cat].begin()){
            	cout << "-1\n";
            }else{
                --it;
                int p = *it;
            	cout << p << "\n";
           	 	mp[cat].erase(it);
            }  
        }else{
        	cout << "-1\n";
        }
    }else{
    	cout << "error" << "\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int q;
    cin >> q;
    
    unordered_map<string, multiset<int>> mp;
    while(q--){
        solve(mp);
    }
    return 0;
}