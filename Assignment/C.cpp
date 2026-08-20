#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    cin >> n;
    
    queue<int> q;
    for(int i = 1; i <= n; i++){
    	q.push(i);
    }
    bool is_first = true;
    while(!q.empty()){
    	int lucky = q.front();
        q.pop();
        q.push(lucky);
        
        int unlucky = q.front();
        q.pop();
        
        if(is_first){
        	cout << unlucky;
            is_first = false;
        }else{
        	cout << " " << unlucky;
        }
    }
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);
	solve();
    return 0;
}