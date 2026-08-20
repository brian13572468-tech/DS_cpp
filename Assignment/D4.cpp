#include <bits/stdc++.h>
using namespace std;

bool check(int in_l, int in_r, vector<string> &preorder, vector<string> &inorder, vector<string> &postorder, map<string, int> &mp_in, int &pre_idx, int &post_idx){
    if(in_l > in_r){
        return true;
    }

    string root = preorder[pre_idx];

    auto it = mp_in.find(preorder[pre_idx]);
    int in_idx = in_l;
    if(it != mp_in.end()){
        if (in_idx < in_l || in_idx > in_r) {
            return false;
        }
        in_idx = mp_in[preorder[pre_idx]];
        pre_idx++;
    }else{
        return false;
    }

    bool checkleft = check(in_l, in_idx-1, preorder, inorder, postorder, mp_in, pre_idx, post_idx);
    bool checkright = check(in_idx+1, in_r, preorder, inorder, postorder, mp_in, pre_idx, post_idx);
    if(root == postorder[post_idx] && checkleft && checkright){
        post_idx++;
        return true;
    }else{
        return false;
    }

}

void solve() {
    int n;
    cin >> n;

    vector<string> preorder(n);
    vector<string> inorder(n);
    vector<string> postorder(n);
    map<string, int> mp_in;

    for(int i = 0; i < n; i++){
        cin >> preorder[i];
    }
    for(int i = 0; i < n; i++){
        cin >> inorder[i];
    }
    for(int i = 0; i < n; i++){
        cin >> postorder[i];
    }
    for(int i = 0; i < n; i++){
        mp_in[inorder[i]] = i;
    }

    int pre_idx = 0;
    int post_idx = 0;

    bool sign = check(0, n-1, preorder, inorder, postorder, mp_in, pre_idx, post_idx);
    if(sign && pre_idx == n && post_idx == n){
        cout << "yes\n";
    }else{
        cout << "no\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);

    int t;
    cin >> t;

    while(t--){
        solve();
    }
    
    return 0;
}