#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {              
            int priority, pid;
            cin >> priority >> pid;
            pq.push({priority, pid});
        } else if (type == 2) {       
            auto [priority, pid] = pq.top();
            pq.pop();
            cout << priority << " " << pid << "\n";
        } else {                     
            cout << pq.size() << "\n";
        }
    }

    return 0;
}