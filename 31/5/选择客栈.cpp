#include <iostream>
using namespace std;


int n, k, p, cnt;
int clr[1050]; // 颜色
int logg[1050]; // log2表
int dp[1050][30]; // ST表
int main() {
	cin >> n >> k >> p;
	logg[0] = -1; // logg初始化
	for (int i = 1; i <= n; i++) { // O(n)
		cin >> clr[i] >> dp[i][0]; // 输入 
		logg[i] = logg[i >> 1] + 1; // log递推
	}
	for (int j = 1; (1 << j) <= n; j++) { // 预处理ST表 O(n log n)
		for (int i = 1; i + (1 << j) - 1 <= n; i++) {
			dp[i][j] = min(dp[i][j - 1], dp[i + (1 << (j - 1))][j - 1]); // 状态转移方程
		}
	}
	cnt = 0;
	for (int i = 1; i < n; i++) { // 查找 O(n^2)
		for (int j = i + 1; j <= n; j++) {
			if (clr[i] != clr[j]) continue;
			int temp = logg[j - i + 1];
			int minn = min(dp[i][temp], dp[j - (1 << temp) + 1][temp]);
			if (minn <= p) {
				cnt++;
//				printf("%d ~ %d : %d\n", i ,j, minn);
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
/*
12 3 10
0 14
0 12
1 8
2 13
1 8
1 16
2 4
0 14
1 15
1 12
0 16
1 10

1	2	3	4	5	6	7	8	9	10	11	12
0	0	1	2	1	1	2	0	1	1	0	1
14	12	8	13	8	16	4	14	15	12	16	10
		!		!		&					!

3: 5 6 9 10 12
5: 6 9 10 12
6: 12
9: 12
10: 12
*/
