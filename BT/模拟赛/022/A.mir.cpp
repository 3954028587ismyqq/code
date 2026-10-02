#include <algorithm>
#include <cstdio>
using namespace std;


struct node {
	long long x, y, z, d;
};
node a[200010];
long long s, ax, ay;
long long t, n, m, f = 1;
long long c[200010][3]; // 第i个镜子的信息
long long ti[200010][4]; // 记录时序
long long len[200010][4]; // 第i个镜子在j方向上到最近的镜子的距离
long long nxt[200010][4]; // 第i个镜子在j方向上最近的镜子
long long dx[4] = {-1, 1, 0, 0}; // x偏移
long long dy[4] = {0, 0, 1, -1}; // y偏移
long long ct[3][4] = {
	{0, 0, 0, 0}, // 占位符没用
	{3, 2, 1, 0}, // "/"镜子的转换
	{2, 3, 0, 1}  // "\"镜子的转换
};
bool cnt(node x, node y) { // 将x分块
	return (x.x < y.x) || ((x.x == y.x) && (x.y < y.y));
}
bool cnt2(node x, node y) { // 将y分块
	return (x.y < y.y) || ((x.y == y.y) && (x.x < y.x));
}
int main() {
	scanf("%lld%lld%lld", &n, &m, &t);
	for (int i = 1; i <= n; i++) {
		char ch;
		scanf("%lld %lld %ch\n", &a[i].x, &a[i].y, &ch);
		if (ch == '/') c[i][2] = 1;
		else c[i][2] = 2;
		a[i].d = i;
		c[i][0] = a[i].x;
		c[i][1] = a[i].y;
	}
	sort(a + 1, a + n + 1, cnt);
	for (int i = 1; i <= n; i++) {
		if (a[i - 1].x == a[i].x) { // 和前一个建立联系
			len[a[i].d][3] = a[i].y - a[i - 1].y;
			nxt[a[i].d][3] = a[i - 1].d;
		}
		if (a[i + 1].x == a[i].x) { // 和后一个建立联系
			len[a[i].d][2] = a[i + 1].y - a[i].y;
			nxt[a[i].d][2] = a[i + 1].d;
		}
	}
	sort(a + 1, a + n + 1, cnt2);
	for (int i = 1; i <= n; i++) { // 和前一个建立联系
		if (a[i - 1].y == a[i].y) {
			len[a[i].d][0] = a[i].x - a[i - 1].x;
			nxt[a[i].d][0] = a[i - 1].d;
		}
		if (a[i + 1].y == a[i].y) { // 和后一个建立联系
			len[a[i].d][1] = a[i + 1].x - a[i].x;
			nxt[a[i].d][1] = a[i + 1].d;
		}
		if (a[i].y == 0 && a[i].x > 0 && s == 0) { // 寻找第一面镜子
			if (a[i].y < t) {
				s = a[i].d;
				t -= a[i].x;
			} else {
				ax = t;
				ay = 0;
				t = 0;
			}
		}
	}
	if (s == 0) { // 如果根本遇不上镜子
		ax = t;
		ay = 0;
		t = 0;
	}
	while (t) {
		// 如果来过
		if (ti[s][f] != 0) t = t % (ti[s][f] - t); // 直接跳过循环
		ti[s][f] = t; // 记录时序
		f = ct[c[s][2]][f]; // 准备即将跳跃点
		if (len[s][f] < t && nxt[s][f] != 0) { // 能跳完
			t -= len[s][f];
			s = nxt[s][f];
		} else { // 只能跳一点
			ax = c[s][0] + dx[f] * t;
			ay = c[s][1] + dy[f] * t;
			t = 0;
		}
	}
	printf("%lld %lld", ax, ay);
}
