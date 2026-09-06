#include <iostream>
using namespace std;
const int mod = 998244353;


int ans = 0;
int f[21][100010]; // 选i个数重量为j的方案数
int sum[21][100010]; // sum[i][j] = sum(f[i][0 .. j])
int main() {
	int n, x, y;
	cin >> n >> x >> y;
	f[0][0] = 1;
	for (int i = 0; i <= x; i++) {
		sum[0][i] = 1;
	}
	for (int i = 1; i <= 20; i++) { // 个数
		for (int j = 1; j <= x; j++) { // 重量
			f[i][j] = sum[i - 1][j / 2]; //  第i个为j的一半
			if (j > n) f[i][j] = (f[i][j] - sum[i - 1][j - n - 1] + mod) % mod; // 超过n个
			if (j - j / 2 <= y && y <= j) f[i][j] = (f[i][j] - f[i - 1][j - y] + mod) % mod; // 处理包含y
			sum[i][j] = (sum[i][j - 1] + f[i][j]) % mod; // 维护前缀和
		}
	}
	for (int i = 0; i <= 20; i++) ans = (ans + f[i][x]) % mod; // 计算
	printf("%d\n", ans); // 输出
	return 0;
}

