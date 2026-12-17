#include <iostream>
#include <cstring>
using namespace std;


int m, k, sum[505], f[505][505];
void print(int x, int y) {
	if (y == 0)return;
	int t = x;
	while (t >= 1 && sum[x] - sum[t - 1] <= f[k][m]) {
		t--;
	}
	print(t, y - 1);
	cout << t + 1 << " " << x << endl;
}
int main() {
	memset(f, 127, sizeof(f));
	cin >> m >> k;
	for (int i = 1; i <= m; i++) { // 输入并计算前缀和
		cin >> sum[i];
		sum[i] += sum[i - 1];
	}
	for (int i = 1; i <= m; i++) { // 
		f[1][i] = sum[i];
	}
	for (int i = 2; i <= k; i++) { // 第i个人
		for (int j = 1; j <= m; j++) { // 第j本书
			for (int l = i; l < j; l++) { 
				f[i][j] = min(f[i][j], max(f[i - 1][1], sum[j] - sum[l]));
			}
		}
	}
	print(m, k);
	return 0;
}
