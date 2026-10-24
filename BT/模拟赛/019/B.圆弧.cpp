#include <iostream>
using namespace std;


int n, ans, s;
int a[100010];
int f[100010]; // f[i]: 以i结尾的子段的最小和
int dp[100010]; // dp[i]: 以i结尾的子段的最大和
int main() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        dp[i] = max(dp[i - 1] + a[i], 0);
        ans = max(ans, dp[i]);
        s += a[i];
    }
    for (int i = 1; i <= n; i++) {
        f[i] = min(f[i - 1] + a[i], 0);
        ans = max(ans, s - f[i]);
    }
    cout << ans << endl;
    return 0;
}
