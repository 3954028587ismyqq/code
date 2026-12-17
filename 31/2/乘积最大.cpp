#include <iostream>
using namespace std;


char c;
int n, k;
int a[50];
long long f[50][50][10];
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> c; // 输入
		a[i] = c - '0'; // 转化为数字
		f[i][i][0] = a[i]; // 从i到i中间插0个乘号一定是a[i]
	}
	for (int i = 1; i <= n; i++) { // 区间长度
		for (int j = 1; i + j <= n; j++) { // 起始点：j		结束点i + j
			f[j][i + j][0] = f[j][i + j - 1][0] * 10 + a[i + j]; // 上一个区间 + 当前值 = 从j ~ j + i的和
			for (int x = 1; x <= k; x++) { // 乘号数量
				for (int l = j; l < i + j; l++) { // 插入乘号的位置
					for (int m = 0; m < x; m++) { // 左边留m个乘号, 右边留x - m - 1个
						// 状态转移
						f[j][i + j][x] = max(
							f[j][i + j][x],
							f[j][l][m] * f[l + 1][i + j][x - m - 1]
						);
					}
				}
			}
		}
	}
	cout << f[1][n][k] << endl;
	return 0;
}
