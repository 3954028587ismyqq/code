#include <iostream>
#include <string.h>
#include <stdio.h>
#include <algorithm>
using namespace std;


const int MAXN = 110;
char str[MAXN];
int dp[MAXN][MAXN];
bool check(int i, int j) {
	return (str[i] == '(' && str[j] == ')') || (str[i] == '[' && str[j] == ']');
}
int solve(int i, int j) {
	if (dp[i][j] != -1) return dp[i][j];
	if (j <= i)  return dp[i][j] = 0;
	
	dp[i][j] = solve(i + 1, j); ///和谁都不匹配情况
	for (int k = i + 1; k <= j; k++) { ///和其中一个匹配
		if (check(i, k)) {
			dp[i][j] = max(dp[i][j],
				2 + solve(i + 1, k - 1) + solve(k + 1, j));
		}
	}
	return dp[i][j];
}
int main() {
	while (scanf("%s", str) == 1) {
		if (strcmp(str, "end") == 0)
			break;
		memset(dp, -1, sizeof(dp));
		int n = strlen(str);
		printf("%d\n", solve(0, n - 1));
	}
	return 0;
}


