#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; i ++){
        cin >> a[i];
    }
    int k = floor(log2(n));
    vector<vector<int>> st(k, vector<int> (n));
    return 0;
}