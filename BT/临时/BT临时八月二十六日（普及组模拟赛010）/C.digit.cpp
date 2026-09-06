#include <iostream>
#include <cstring>
using namespace std;


int t, ans;
int d[10], s[10];
bool f[10][11][105];

// 偶数位直接*2，奇数位结尾要再减1
int func(int i, int j) {
	return (i <= j) ? j * 2 : i * 2 - 1;
}
int main() {
	cin >> t;
	while (t--) {
		// 初始化最小位数为极大值
		ans = 0x3fffffff;

		// 读取数字序列并计算前缀和
		for (int i = 1; i <= 9; i++) {
			cin >> d[i]; // 输入数字
			s[i] = s[i - 1] + d[i]; // 计算前缀和
		}

		// 初始化动态规划数组
		memset(f, 0, sizeof(f));
		f[0][0][0] = 1; // 初始状态

		for (int i = 0; i < 9; i++) { // 处理每个数字
			for (int j = 0; j < 11; j++) { // 枚举当前模11的值
				for (int k = 0; k <= s[i]; k++) { // 当前已使用的数字的和
					if (f[i][j][k]) { // 如果当前状态可达
						// 添加0到当前数字的数量
						for (int p = 0; p <= d[i + 1]; p++) {
							// 这里考虑了数字位置的权重
							int t = (j + (2 * p - d[i + 1]) * (i + 1)) % 11;
							t = (t + 11) % 11;
							f[i + 1][t][k + p] = 1; // 向后递推
						}
					}
				}
			}
		}

		// 查找所有满足条件的最小位数
		for (int k = 0; k <= s[9]; k++) {
			if (f[9][0][k]) { // 最后模11为0
				ans = min(ans, func(k, s[9] - k)); // 计算位数
			}
		}

		// 输出结果
		if (ans == 0x3fffffff) cout << -1 << endl; // 无解
		else cout << ans << endl;
	}
	return 0;
}

