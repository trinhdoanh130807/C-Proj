// Bus inter-city: chi phí ít nhất đi từ thành phố 1 đến thành phố n
// Input : n m, n dòng "C[i] D[i]", rồi m dòng "u v" (đường 2 chiều)
// Output: chi phí nhỏ nhất (-1 nếu không đi được)
// Ý tưởng: Dijkstra trên đồ thị ngầm định: cạnh có hướng u -> v với trọng số C[u]
//   nếu số đoạn đường ngắn nhất từ u đến v <= D[u].
//   Thay vì lưu ma trận dist[u][v] (n^2 bộ nhớ), mỗi khi lấy u ra khỏi hàng đợi
//   ta chạy BFS từ u giới hạn độ sâu D[u] và relax luôn các đỉnh với tới được.
//   Độ phức tạp O(n*(n+m)) thời gian, O(n+m) bộ nhớ.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ll> C(n + 1);
    vector<int> D(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld %d", &C[i], &D[i]);
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    const ll INF = LLONG_MAX / 4;
    vector<ll> cost(n + 1, INF);
    vector<int> hop(n + 1, -1);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<>> pq;
    vector<int> q;

    cost[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > cost[u]) continue;
        if (u == n) break;

        // BFS từ u, tối đa D[u] đoạn đường
        q.clear();
        q.push_back(u);
        hop[u] = 0;
        for (size_t h = 0; h < q.size(); h++) {
            int x = q[h];
            if (hop[x] == D[u]) continue;
            for (int y : adj[x])
                if (hop[y] < 0) {
                    hop[y] = hop[x] + 1;
                    q.push_back(y);
                }
        }
        for (int v : q) {
            if (v != u && d + C[u] < cost[v]) {
                cost[v] = d + C[u];
                pq.push({cost[v], v});
            }
            hop[v] = -1;  // reset cho lần BFS sau
        }
    }

    printf("%lld\n", cost[n] >= INF ? -1LL : cost[n]);
    return 0;
}
