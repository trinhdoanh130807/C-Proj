// Strongly connected components: đếm số thành phần liên thông mạnh
// Input : N M, rồi M dòng "a b" (cạnh có hướng a -> b)
// Output: số TPLTM
// Ý tưởng (Kosaraju):
//   1) DFS trên G, ghi lại thứ tự kết thúc của các đỉnh.
//   2) Dựng GT (đảo chiều mọi cạnh).
//   3) DFS trên GT, xét đỉnh theo thứ tự kết thúc giảm dần;
//      mỗi lần phải bắt đầu một DFS mới = một TPLTM mới.
// Cài đặt DFS bằng stack tự quản (tránh tràn stack). Độ phức tạp O(N + M).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<int>> g(n + 1), gt(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        g[a].push_back(b);
        gt[b].push_back(a);
    }

    // Bước 1: thứ tự kết thúc trên G
    vector<char> visited(n + 1, 0);
    vector<int> order, it(n + 1, 0);
    for (int s = 1; s <= n; s++) {
        if (visited[s]) continue;
        vector<int> st = {s};
        visited[s] = 1;
        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)g[u].size()) {
                int v = g[u][it[u]++];
                if (!visited[v]) {
                    visited[v] = 1;
                    st.push_back(v);
                }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }

    // Bước 2 + 3: DFS trên GT theo thứ tự kết thúc giảm dần
    fill(visited.begin(), visited.end(), 0);
    int scc = 0;
    for (int i = n - 1; i >= 0; i--) {
        int s = order[i];
        if (visited[s]) continue;
        scc++;
        vector<int> st = {s};
        visited[s] = 1;
        while (!st.empty()) {
            int u = st.back();
            st.pop_back();
            for (int v : gt[u])
                if (!visited[v]) {
                    visited[v] = 1;
                    st.push_back(v);
                }
        }
    }

    printf("%d\n", scc);
    return 0;
}
