#include <iostream>
#include <algorithm>
using namespace std;


int n, m;
int h[100010];
int v = 0, p = 1;
long long ans = 0;
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> h[i];
	}
	sort(h + 1, h + n + 1);
	while (p <= n && m > 0) { // 还有入且还有魔法值
		int x = h[p] - v; // 减去群体伤害
		if (x <= 0) ++p; // 如果已经鼠了就直接跳过
		else {
			if (p + 1 < n || x == 1) ++v; // 如果不止两个入/当前入血量唯一(不浪费)
			else h[p] -= 2; // 否则重击
			ans += (long long)(n - p + 1); // 记数收到的伤害
			--m; // 减少魔法值 
		}
	}
	if (p <= n) { // 还有入存活
		long long sum = 0;
		for (int i = p; i <= n; i++) { // 遍历每个入
			sum += h[i] - v; // 不断累加是因为前面的会多次收到后面的攻击这样可以免去乘法计算提高效率
			ans += sum; // 记数伤害
		}
	}
	cout << ans - n << endl;
	return 0;
}
