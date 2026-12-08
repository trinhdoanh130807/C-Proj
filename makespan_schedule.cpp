// Make span schedule: thời gian sớm nhất hoàn thành toàn bộ project
// Input : n m, d(1..n), rồi m dòng "i j" (j chỉ làm sau khi i xong)
// Output: thời gian hoàn thành sớm nhất
// Ý tưởng: đồ thị có hướng (DAG). Đỉnh bậc vào = 0 bắt đầu ở t = 0.
//   Duyệt kiểu BFS (Kahn) theo thứ tự tô-pô:
//     start[j] = max over (i -> j) của start[i] + d[i]
//   Đáp án = max over mọi i của start[i] + d[i]  (đường đi dài nhất trên DAG).
//   Độ phức tạp O(n + m).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<ll> d(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &d[i]);

    vector<vector<int>> adj(n + 1);
    vector<int> indeg(n + 1, 0);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        indeg[b]++;
    }

    vector<ll> start(n + 1, 0);
    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (indeg[i] == 0) q.push(i);

    ll ans = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ll finish = start[u] + d[u];
        ans = max(ans, finish);
        for (int v : adj[u]) {
            start[v] = max(start[v], finish);
            if (--indeg[v] == 0) q.push(v);
        }
    }

    printf("%lld\n", ans);
    return 0;
}
