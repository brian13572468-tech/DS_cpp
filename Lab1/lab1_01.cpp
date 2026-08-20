#include <bits/stdc++.h>
using namespace std;

long long mod = 1e9+7;

struct matrix{
    vector<vector<long long>> m;
    
    friend matrix operator*(matrix a,matrix b){
        matrix c;
        c.m = {{0, 0},{0, 0}};
        
        for(int i = 0; i < 2; i++){
        	for(int j = 0; j < 2; j++){
                for(int k = 0; k < 2; k++){
                    c.m[i][j] = ((c.m[i][j] + a.m[i][k]*b.m[k][j]) % mod) % mod;
                }
            }
        }
        return c;
    }
};

matrix fast_pow(matrix a, long long n){
    if(n == 1){
    	return a;
    }
	if(n % 2 == 0){
    	matrix half = fast_pow(a, n/2);
        
        return half*half;
    }else{
        return a * fast_pow(a, n - 1);
    }
    
}

int main(){
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    long long f1, f2, a_coeff, b_coeff, n;
    cin >> f1 >> f2 >> a_coeff >> b_coeff >> n;
    
    if (n == 1) {
        cout << f1 % mod << "\n";
        return 0;
    }
    if (n == 2) {
        cout << f2 % mod << "\n";
        return 0;
    }
    
    matrix T;
    T.m = {{b_coeff % mod, a_coeff % mod},{1, 0}};
    
    matrix result = fast_pow(T, n - 2);
    
    long long Ans = (result.m[0][0] * (f2 % mod) + result.m[0][1] * (f1 % mod)) % mod;
    cout << Ans;
    return 0;  
}