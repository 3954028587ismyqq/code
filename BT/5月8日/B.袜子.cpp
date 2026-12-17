#include <algorithm>
#include <iostream>
#include <cstring>
#include <set>
using namespace std;


int a[400010];
int n, m, k, t;
multiset<int> s;
// 第i个, 向前连/向后连/单出, 是否单出过
int dp[400010][3][2];
int main() {
	memset(dp, 0x3f, sizeof(dp));
	scanf("%d%d", &n, &k);
	for (int i = 1; i <= n; i++) {
		s.insert(i);
		s.insert(i);
	}
	for (int i = 1; i <= k; i++) {
		scanf("%d", &t);
		s.erase(s.find(t));
	}
	for (int x : s){
		a[++m] = x;
		//		cout << a[m] << " ";
	}
	//	cout << endl;
	dp[0][0][0] = 0;
	for (int i = 1; i <= m; i++) {
		dp[i][0][0] = dp[i - 1][1][0] + (a[i] - a[i - 1]);
		dp[i][1][0] = dp[i - 1][0][0];
		dp[i][0][1] = dp[i - 1][1][1] + (a[i] - a[i - 1]);
		dp[i][1][1] = min(dp[i - 1][2][1], dp[i - 1][0][1]);
		dp[i][2][1] = dp[i - 1][0][0];
	}
	printf("%d\n", min(dp[m][0][m & 1], dp[m][2][m & 1]));
	return 0;
}
