#include<cstdio>
#include<cstring>
#include<string.h>
#include<algorithm>
#include<iostream>
#include<stdlib.h>
using namespace std;


long long dp[1005][1005];
long long a[1005][1005];
int main() {
	int t;
	cin >> t;
	while (t--) {
		memset(dp, 0, sizeof(dp));
		memset(a, 0, sizeof(a));
		char s[1005];
		long long m;
		scanf("%s", s + 1);
		scanf("%lld", &m);
		int slen = strlen(s + 1);
		
		for (int i = 1; i <= slen; i++) {
			for (int j = i; j <= slen; j++) {
				a[i][j] = a[i][j - 1] * 10 + (s[j] - '0');
			}
		}
		for (int i = 1; i <= slen; i++)
			dp[i][0] = a[1][i]; //边界情况    没有*号时区间数值
		
		for (int cnt = 1; cnt < m; cnt++) { //m-1个*号
			for (int i = 1; i <= slen; i++) { //前i个数
				for (int k = 1; k < i; k++) { //分割点插入第cnt个*号
					dp[i][cnt] = max(dp[i][cnt], dp[k][cnt - 1] * a[k + 1][i]);
				}
			}
		}
		printf("%lld\n", dp[slen][m - 1]);
	}
}


