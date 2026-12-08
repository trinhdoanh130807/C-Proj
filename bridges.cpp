// Bridges: đếm số đỉnh khớp và số cầu của đồ thị vô hướng
// Input : N M, rồi M dòng a b
// Output: <số đỉnh khớp> <số cầu>
// Ý tưởng: DFS với Num[u] (thứ tự thăm) và Low[u] (Num nhỏ nhất với tới được).
//   - Cạnh (p,u) là cầu     <=> Low[u] >  Num[p]
//   - p (không phải gốc) là khớp <=> tồn tại con u có Low[u] >= Num[p]
//   - Gốc là khớp <=> có >= 2 con trong cây DFS
// Cài đặt DFS bằng stack tự quản để không bị tràn stack khi N lớn.
// Bỏ qua cạnh cha theo *id cạnh* (không theo đỉnh cha) để xử lý đúng cạnh song song.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    vector<vector<pair<int, int>>> adj(n + 1);  // (đỉnh kề, id cạnh)
    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        if (a == b) continue;  // khuyên không ảnh hưởng
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }

    vector<int> num(n + 1, 0), low(n + 1, 0), parentEdge(n + 1, -1), it(n + 1, 0);
    vector<char> isArt(n + 1, 0);
    int timer = 0, bridges = 0;

    for (int s = 1; s <= n; s++) {
        if (num[s]) continue;
        int rootChildren = 0;
        vector<int> st = {s};
        num[s] = low[s] = ++timer;

        while (!st.empty()) {
            int u = st.back();
            if (it[u] < (int)adj[u].size()) {
                auto [v, id] = adj[u][it[u]++];
                if (id == parentEdge[u]) continue;
                if (num[v]) {
                    low[u] = min(low[u], num[v]);  // cạnh ngược
                } else {
                    parentEdge[v] = id;
                    num[v] = low[v] = ++timer;
                    st.push_back(v);               // cạnh cây
                }
            } else {
                st.pop_back();                     // u đã duyệt xong
                if (st.empty()) break;
                int p = st.back();
                low[p] = min(low[p], low[u]);
                if (low[u] > num[p]) bridges++;
                if (p == s) rootChildren++;
                else if (low[u] >= num[p]) isArt[p] = 1;
            }
        }
        if (rootChildren >= 2) isArt[s] = 1;
    }

    int arts = 0;
    for (int i = 1; i <= n; i++) arts += isArt[i];
    printf("%d %d\n", arts, bridges);
    return 0;
}
