#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(0); cin.tie(0); 
    
    int n;
    cin >> n;
    list<int> li;
    
    while(n--){
    	string opt;
    	cin >> opt;
        
        if(opt == "IH"){
            int val;
            cin >> val;
            li.push_front(val);
        }else if(opt == "IT"){
        	int val;
            cin >> val;
            li.push_back(val);
        }else if(opt == "RH"){
            if(!li.empty()){
                li.pop_front();
            }
        }else if(opt == "RT"){
            if(!li.empty()){
                li.pop_back();
            }
        }else if(opt == "S"){
        	int val;
            cin >> val;
            if (li.empty()) {
                cout << "E" << "\n";
            }else{
                bool sign = false;
                for(int num : li){
                    if(num == val){
                        sign = true;
                        break;
                    }
                }
                if(sign == true){
                    cout << "Y" << "\n";
                }else{
                    cout << "N" << "\n";
                }
            }
            
        }else if(opt == "O"){
            if (li.empty()) {
                cout << "E" << "\n";
            }else{
                bool is_first = true;
                for(int num : li){
                	if(is_first){
                        cout << num;
                        is_first = false;
                    }else{
                        cout << " " << num;
                    }
                }
                
                cout << "\n";
            }
        }
    }
	
    return 0;
}