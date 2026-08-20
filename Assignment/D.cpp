#include <bits/stdc++.h>
using namespace std;

vector<string> pre, in_, post;
unordered_map<string,int> pos;


bool check(int pl, int il, int sl, int len) {
    if (len <= 0){
    	return true;
    } 
    
    const string& root = pre[pl];
    if (post[sl + len - 1] != root){
        return false;
    } 
    auto it = pos.find(root);
    if (it == pos.end()) return false;
    int k = it->second;
    if (k < il || k >= il + len) return false;
    int L = k - il;                       
    return check(pl + 1, il, sl, L) &&
           check(pl + 1 + L, k + 1, sl + L, len - 1 - L);
}

void solve() {
    int n; cin >> n;
    pre.assign(n, ""); in_.assign(n, ""); post.assign(n, "");
    for (auto &s : pre)  cin >> s;
    for (auto &s : in_)  cin >> s;
    for (auto &s : post) cin >> s;
    pos.clear(); pos.reserve(n * 2);
    for (int i = 0; i < n; i++) pos[in_[i]] = i;
    cout << (check(0, 0, 0, n) ? "yes\n" : "no\n");
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int t;
    if (cin >> t) while (t--) solve();
    return 0;
}