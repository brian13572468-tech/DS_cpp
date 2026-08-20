#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    const ll INF = LLONG_MAX;

    vector<vector<pair<int, ll>>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        adj[a].push_back({b, c});
    }

    // 分層 Dijkstra：把「有沒有用過折價券」也當成狀態的一部分。
    // dist[v][0]：到達 v，折價券【還沒用】的最小花費
    // dist[v][1]：到達 v，折價券【已經用掉】的最小花費
    vector<array<ll, 2>> dist(n + 1, {INF, INF});
    dist[1][0] = 0;

    // State = (目前累積花費 d, 節點 u, 券的狀態 k)
    using State = tuple<ll, int, int>;
    priority_queue<State, vector<State>, greater<State>> pq;   // 小根堆：每次取花費最小的狀態
    pq.push({0, 1, 0});

    while (!pq.empty()) {
        auto [d, u, k] = pq.top();
        pq.pop();
        if (d > dist[u][k]) continue;                 // 過期的舊狀態，跳過

        for (auto [v, c] : adj[u]) {
            // ① 這班照原價付：券的狀態 k 不變
            if (d + c < dist[v][k]) {
                dist[v][k] = d + c;
                pq.push({dist[v][k], v, k});
            }
            // ② 在這班用券打對折：只有在還沒用過（k == 0）時才能用，用完後變成 k = 1
            if (k == 0) {
                ll nd = d + c / 2;                    // ⌊c/2⌋，整數除法自動向下取整
                if (nd < dist[v][1]) {
                    dist[v][1] = nd;
                    pq.push({nd, v, 1});
                }
            }
        }
    }

    // 因為 c >= 1，⌊c/2⌋ <= c，用券永遠不會變貴，所以 dist[n][1] 一定 <= dist[n][0]。
    // 為求穩妥仍取兩者最小值。
    cout << min(dist[n][0], dist[n][1]) << "\n";
    return 0;
}