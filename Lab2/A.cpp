#include <bits/stdc++.h>
using namespace std;

array<int, 200020> preorder;
array<int, 200020> inorder;

template<typename T>
struct Node{
public:
    Node(const T &value) : value(value), left(nullptr), right(nullptr) {}
    
    T value;
    Node<T> *left;
    Node<T> *right;
};

Node<int>* build(int in_l, int in_r){
    if(in_l >= in_r){
    	return nullptr;
    }
    static int preorder_index = 0;
    int inorder_index = in_l;
    for(; inorder_index <= in_r; inorder_index++){
    	if(preorder[preorder_index] == inorder[inorder_index])
            break;
    }
    Node<int>* root = new Node(preorder[preorder_index]);
    ++preorder_index;
    
    root->left = build(in_l, inorder_index);
    root->right = build(inorder_index + 1, in_r);
    
    return root;
}

void postorder(Node<int>* current){
	if(current == nullptr){
    	return;
    }
    postorder(current->left);
    postorder(current->right);
    cout << current->value << ' ';
}

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);
    int n;
    cin >> n;
    
    for(int i = 0; i < n; i++){
    	cin >> preorder[i];
    }
    for(int i = 0; i < n; i++){
    	cin >> inorder[i];
    }
    
    Node<int>* result = build(0, n);
    postorder(result);
    
	return 0;
}