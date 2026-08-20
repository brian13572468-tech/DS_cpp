#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n;
    cin >> n;

    vector<int> array(n,0);
    for(auto &x : array){
        cin >> x;
    }

    sort(array.rbegin(), array.rend());

    for(auto x : array){
        cout << x << "\n";
    }
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    solve();
    return 0;
}

// #include <bits/stdc++.h>
// using namespace std;

// int main(){
//     ios_base::sync_with_stdio(false);
//     cin.tie(NULL);
    
//     int n;
//     cin >> n;
    
//     vector<int> arr1(n);
//     for(int i = 0; i < n; i++){
//         cin >> arr1[i];
//     }
    
//     for(int i = n-1; i >= 0; i--){
//         for(int j = 0; j < i; j++){
//             if(arr1[j + 1] > arr1[j]){
//                 swap(arr1[j + 1],arr1[j]);
//             }
//         }
//     }
    

//     for (int i = 0; i < n; i++){
//         cout << arr1[i] << " ";
//     }
    
//     return 0;
// }