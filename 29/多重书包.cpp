#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;


int n, v, f = 0;
int dp[2][1010];
int w[21], c[21], num[21];
int main() {
	cin >> n >> v;
	for (int i = 1; i <= n; ++i) {
		cin >> w[i] >> c[i] >> num[i];
	}
	//i表示每种物品的下标
	for (int i = 1; i <= n; ++i) {
		//j表示背包的体积容量
		for (int j = 0; j <= v; ++j) {
			//第i个物品选择k个
			for (int k = 0; k <= num[i]; ++k) {
				if (j >= c[i] * k) {
					dp[f][j] = max(dp[f][j], dp[1 - f][j - c[i] * k] + w[i] * k);
				} else {
					break;
				}
			}
		}
		f = 1 - f;
	}
	cout << dp[1 - f][v] << endl;
	return 0;
}
