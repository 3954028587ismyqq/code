#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


const long long INF = 1e18;

long long S[5005]; // 前缀和
int opt[5005][5005]; // opt[i][j] 记录最优根节点
long long dp[5005][5005]; // dp[i][j] 记录最小代价

int main() {
    int n;
    if (!(cin >> n)) return 0;
    
    for (int i = 1; i <= n; ++i) {
        long long x;
        cin >> x;
        S[i] = S[i - 1] + x;
        dp[i][i] = x;       // 单节点的子树代价就是其访问次数
        opt[i][i] = i;      // 单节点的根节点就是自己
    }
    
    // 区间长度从 2 开始枚举
    for (int len = 2; len <= n; ++len) {
        for (int i = 1; i + len - 1 <= n; ++i) {
            int j = i + len - 1;
            dp[i][j] = INF;
            
            // 利用 Knuth 优化确定枚举范围
            int l = opt[i][j - 1];
            int r = opt[i + 1][j];
            
            // 枚举根节点 k
            for (int k = l; k <= r; ++k) {
                long long cost = dp[i][k - 1] + dp[k + 1][j] + S[j] - S[i - 1];
                if (cost < dp[i][j]) {
                    dp[i][j] = cost;
                    opt[i][j] = k;
                }
            }
        }
    }
    cout << dp[1][n] << endl;
    return 0;
}
