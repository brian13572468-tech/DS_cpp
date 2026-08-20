#include <bits/stdc++.h>
using namespace std;

vector<string> preorder(200020);
vector<string> inorder(200020);
vector<string> postorder(200020);

struct Node{
    Node(string val) : val(val), left(nullptr), right(nullptr) {}

    string val;
    Node* left;
    Node* right;
};

Node* build(int in_l, int in_r, int &pre_idx){
    if(in_l > in_r){
        return nullptr;
    }

    int in_idx = in_l;
    for(; in_idx <= in_r; in_idx ++){
        if(preorder[pre_idx] == inorder[in_idx]){
            break;
        }
    }

    Node* root = new Node(preorder[pre_idx]);
    pre_idx++;
    root->left = build(in_l, in_idx-1, pre_idx);
    root->right = build(in_idx+1, in_r, pre_idx);

    return root;
}

void buildpostorder(Node* current, vector<string> &output){
    if(current == nullptr){
        return;
    }
    buildpostorder(current->left, output);
    buildpostorder(current->right, output);
    output.push_back(current->val); 
}

void solve(){
    int t;
    cin >> t;

    while(t--){
        int n;
        cin >> n;
        
        preorder.resize(n);
        inorder.resize(n);
        postorder.resize(n);
        for(int i = 0; i < n; i++){
            cin >> preorder[i];
        }
        for(int i = 0; i < n; i++){
            cin >> inorder[i];
        }
        for(int i = 0; i < n; i++){
            cin >> postorder[i];
        }

        int pre_idx = 0;

        Node* result = build(0, n-1, pre_idx);
        vector<string> ans1; 
        buildpostorder(result, ans1);
        if(ans1 == postorder){
            cout << "yes" << "\n";
        }else{
            cout << "no" << "\n";
        }

    }

}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0); cout.tie(0);
    solve();
    return 0;
}