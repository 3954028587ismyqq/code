#include <bits/stdc++.h>
using namespace std;

const long long NN = 998244353;
unordered_map<long long, long long> used;

long long dfs(long long x) {
    if (x < 4) return x;
    if (used[x] != 0) {
        return used[x];
    }
    used[x] = (dfs(x / 2) * dfs((x + 1) / 2)) % NN;
    return used[x];
}

signed main() {
    long long n;
    cin >> n;
    cout << dfs(n) << "\n";
}
