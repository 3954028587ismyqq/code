#include <algorithm>
#include <iostream>
#include <stdio.h>
#include <string>
#include <map>
using namespace std;



int n, m, k;
int a[2005], b[2005];
int dp[2005][2005];
int dir[10][10] {
	{0, 0, 0, 0, 0, 0, 0},   //
	{0, 5, -1, -2, -1, -3},  //  A
	{0, -1, 5, -3, -2, -4},  //  C
	{0, -2, -3, 5, -2, -2},  //  G
	{0, -1, -2, -2, 5, -1},  //  T
	{0, -3, -4, -2, -1, 0}   //  -
};
int id(char c) {
	if (c == 'A') {
		return 1;
	} else if (c == 'C') {
		return 2;
	} else if (c == 'G') {
		return 3;
	} else if (c == 'T') {
		return 4;
	}
	return 0;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		char ch;
		cin >> ch;
		a[i] = id(ch);
	}
	cin >> m;
	for (int i = 1; i <= m; i++) {
		char ch;
		cin >> ch;
		b[i] = id(ch);
	}

	dp[0][0] = 0;
	for (int i = 1; i <= n; i++) {
		dp[i][0] = dp[i - 1][0] + dir[a[i]][5];
	}
	for (int i = 1; i <= m; i++) {
		dp[0][i] = dp[0][i - 1] + dir[5][b[i]];
	}

	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			int t1, t2 ,t3;
			t1 = dp[i - 1][j - 1] + dir[a[i]][b[j]];
			t2 = dp[i - 1][j] + dir[a[i]][5];
			t3 = dp[i][j - 1] + dir[5][b[j]];
			dp[i][j] = max({t1, t2, t3});
		}
	}
//	cout << endl;
//	for (int i = 0; i <= n; i++) {
//		for (int j = 0; j <= m; j++) {
//			cout << dp[i][j] << "\t";
//		}
//		cout << endl;
//	}
//	cout << endl;
	cout << dp[n][m] << endl;
	return 0;
}

