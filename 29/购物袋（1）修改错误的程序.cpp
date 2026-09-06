#include <cstdio>
#include <iostream>
#include <cstring>
#include <algorithm>
using namespace std;
int dp[2][20000], a[30];  // a 数组保存每件物品的体积
int main() {
	int v, n;
	cin >> v >> n;
	int flag = 0;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		for (int j = 0; j <= v; j++) {
			if (j >= a[i]) {
				//error:没有使用滚动的下标
				dp[flag][j] = max(dp[1 - flag][j], dp[1 - flag][j - a[i]] + a[i]);
			} else {
				dp[flag][j] = dp[1 - flag][j];
			}
		}
		//error:缺少滚动
		flag = 1 - flag;
	}
	//error:下标只填了一个
	//error:没有用v去减`
	cout << v - dp[1 - flag][v] << endl;
	return 0;
}
