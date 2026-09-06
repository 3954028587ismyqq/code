#include <iostream>
#include <cstring>
using namespace std;

const uint32_t mod = 1e9 + 7;


char ch;
int n, m;
char s[5010];
char t[5010];
int sums1[5010];
int sums2[5010];
int sumt1[5010];
int sumt2[5010];
// 使用s串的前i个和t串的前j个的可行数
uint32_t dp[5010][5010];
int main() {
	// 快读+初始化
	while (ch = getchar(), ch == '(' || ch == ')') {
		s[++n] = ch;
		sums1[n] = sums1[n - 1];
		sums2[n] = sums2[n - 1];
		if (ch == '(') sums1[n]++;
		if (ch == ')') sums2[n]++;
	}
	s[n + 1] = '\0';
	while (ch = getchar(), ch == '(' || ch == ')') {
		t[++m] = ch;
		sumt1[m] = sumt1[m - 1];
		sumt2[m] = sumt2[m - 1];
		if (ch == '(') sumt1[m]++;
		if (ch == ')') sumt2[m]++;
	}
	t[m + 1] = '\0';
//	cout << (s + 1) << "  " << (t + 1);
//	printf("\nsums1: ");
//	for (int i = 1; i <= n; i++) printf("%d ", sums1[i]);
//	printf("\nsums2: ");
//	for (int i = 1; i <= n; i++) printf("%d ", sums2[i]);
//	printf("\nsumt1: ");
//	for (int i = 1; i <= n; i++) printf("%d ", sumt1[i]);
//	printf("\nsumt2: ");
//	for (int i = 1; i <= n; i++) printf("%d ", sumt2[i]);
//	printf("\n");
	dp[0][0] = 1;
	for (int i = 0; i <= n; i++) {
		for (int j = 0; j <= m; j++) {
			int k = (sums1[i] - sums2[i]) + (sumt1[j] - sumt2[j]);
			if (k >= 0) {
				if (i > 0) dp[i][j] = (dp[i][j] + dp[i - 1][j]) % mod;
				if (j > 0) dp[i][j] = (dp[i][j] + dp[i][j - 1]) % mod;
			}
//			cout << k << " ";
		}
//		cout << endl;
	}
//	cout << endl;
//	for (int i = 0; i <= n; i++) {
//		for (int j = 0; j <= m; j++) {
//			cout << dp[i][j] << " ";
//		}
//		cout << endl;
//	}
	cout << dp[n][m] << endl;
	return 0;
}
