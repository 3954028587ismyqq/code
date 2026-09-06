#include <algorithm>
#include <iostream>
#include <cstring>
#include <cmath>
using namespace std;


int n, cnt;
int region[160];
double ans, maxn;
bool g[160][160];
double d[160][160];
int x[160], y[160];
double diameter[160];
double farthest[160];
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		scanf("%d%d", x + i, y + i);
		g[i][i] = 1;
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			scanf("%1d", &g[i][j]);
			if (g[i][j]) {
				g[j][i] = g[i][j];
				int x_ = (x[i] - x[j]) * (x[i] - x[j]);
				int y_ = (y[i] - y[j]) * (y[i] - y[j]);
				d[i][j] = sqrt(x_ + y_);
			} else {
				d[i][j] = 0x3f3f3f3f;
			}
		}
	}
	for (int k = 1; k <= n; k++) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				g[i][j] = g[i][j] || (g[i][k] && g[k][j]);
				d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
			}
		}
	}
	// 划分区域
	cnt = 0;
	for (int i = 1; i <= n; i++) {
		if (!region[i]) {
			cnt++;
			for (int j = 1; j <= n; j++) {
				if (g[i][j]) {
					region[j] = cnt;
				}
			}
		}
	}
	// 计算各点最远点和区域直径
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (g[i][j]) {
				farthest[i] = max(farthest[i], d[i][j]);
			}
		}
		diameter[region[i]] = max(diameter[region[i]], farthest[i]);
	}
	// 计算最小最大直径
	ans = 0x3f3f3f3f;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (region[i] == region[j]) continue;
			int x_ = (x[i] - x[j]) * (x[i] - x[j]);
			int y_ = (y[i] - y[j]) * (y[i] - y[j]);
			maxn = max({
				diameter[region[i]],
				diameter[region[j]],
				farthest[i] + farthest[j] + sqrt(x_ + y_)
				});
			ans = min(ans, maxn);
		}
	}
	
//	printf("\n");
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			if (g[i][j]) printf("\033[32m%d\033[0m", region[i]);
//			else printf("0");
//		}
//		printf("\n");
//	}
//	
//	printf("\n");
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			if (g[i][j]) printf("\033[32m%.2f\t\033[0m", d[i][j]);
//			else printf("0\t");
//		}
//		printf("\n");
//	}
//	
//	printf("\n");
//	for (int i = 1; i <= n; i++) {
//		printf("%.2f\t", farthest[i]);
//	}
//	
//	printf("\n");
//	for (int i = 1; i <= cnt; i++) {
//		printf("%.2f\t", diameter[i]);
//	}
//	printf("\n");
//	
//	printf("\n");
	printf("%.6f\n", ans);
	return 0;
}
