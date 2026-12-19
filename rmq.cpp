#include <bits/stdc++.h>
using namespace std;
int rmq(int l, int r, vector<vector<int>> &tab){
    int len = r - l + 1;
    int a = floor(log2(len));
    return min(tab[a][l], tab[a][r - (1 << a) + 1]);
}
int main () {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL); 
    int n;
    cin >> n;
    vector<int> a(n); 
    for(int i = 0; i < n; i ++){
        cin >> a[i];
    }
    int m = floor(log2(n));
    vector<vector<int>> tab(m + 1, vector<int> (n));
    for(int i = 0; i < n; i ++){
        tab[0][i] = a[i];
    }
    for(int i = 1; i <= m; i ++){
        for(int j = 0; j + (1 << i) <= n; j ++){
            tab[i][j] = min(tab[i - 1][j], tab[i - 1][j + (1 << (i - 1))]); 
        }           
    }
    long long res = 0;
    int nums;
    cin >> nums;
    for(int i = 0; i < nums; i ++){
        int l, r;
        cin >> l >> r;
        res += rmq(l, r, tab);
    }
    cout << res;
}