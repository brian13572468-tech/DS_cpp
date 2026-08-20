#include <bits/stdc++.h>
using namespace std;

void solve(){
    int n, q;
    cin >> n >> q;

    vector<int> sum(n+1,0);
    for(int i = 1; i <= n; i++){
        int element;
        cin >> element;
        sum[i] = sum[i-1] + element;
        //cout << sum[i] << "\n";
    }

    while(q--){
        int l, r;
        cin >> l >> r;
        
        int result = sum[r] - sum[l-1];
        cout << result << "\n";
    }
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    solve();
    return 0;
}

// #include <bits/stdc++.h>
// using namespace std;

// class RangeSum{
// public:
//     RangeSum(int n, int q) : size(n), que(q){}
    
//     vector<long long> MyArray(){
//         vector<long long> myarray(size+1,0);
//         for(int i = 1; i <= size; i++){
//             cin >> myarray[i];
//         }
//         return myarray;
//     }
    
//     vector<long long> Sum(vector<long long>& array){
//         vector<long long> prefix(size + 1,0);
//         for(int i = 1; i <= size; i++){
//             prefix[i] = prefix[i-1] + array[i];
//         }
//         return prefix;
//     }
//     long long BlockSum(int l, int r, vector<long long>& prefix){
//         long long result = 0;
//         result = prefix[r] - prefix[l-1];
//         return result;
//     }
// private:
//     int size;
//     int que;
// };

// int main(){
//     int n, q;
//     cin >> n >> q;
//     RangeSum Ans(n,q);
//     vector<long long> myarray = Ans.MyArray();
//     vector<long long> prefix = Ans.Sum(myarray);
    
//     for(int i = 0; i < q; i++){
//         int l, r;
//         cin >> l >> r;
//         long long result = Ans.BlockSum(l,r,prefix);
//         cout << "outcome: " << result << "\n";
//     }
    
//     return 0;
// }