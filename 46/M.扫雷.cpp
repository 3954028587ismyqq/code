#include<bits/stdc++.h>
using namespace std;
const int N = 110, p = 10000;
const int fx[] = {0, 0, 1, 1, 1, -1, -1, -1, 1, -1, -1, 0, 1, -1, 0, 1};
struct cxk {
	int x, y;
};
queue<cxk> q;
char a[N][N];
int n, m, k, w, w1, k1, ans, c[10010][N];
bool vis[N][N];
int C(int x, int y) { //统计周围可能是雷的个数
	int tot = 0;
	for (int i = 0; i < 8; i++) {
		int xx = x + fx[i], yy = y + fx[i + 8];
		if (a[xx][yy] == '.' || a[xx][yy] == '+')tot++;
	}
	return tot;
}
int c1(int x, int y) { //统计周围一定是雷的个数
	int tot = 0;
	for (int i = 0; i < 8; i++) {
		int xx = x + fx[i], yy = y + fx[i + 8];
		if (a[xx][yy] == '+')tot++;
	}
	return tot;
}
bool fri(int x, int y) { //判断这个地方周围有没有限制条件
	for (int i = 0; i < 8; i++) {
		int xx = x + fx[i], yy = y + fx[i + 8];
		if (a[xx][yy] >= '0' && a[xx][yy] <= '9')return true;
	}
	return false;
}
bool check() { //判断有没有能判雷的还没有判的地方
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++)
			if (a[i][j] >= '0' && a[i][j] <= '9' && c1(i, j) != a[i][j] - '0')return false;
	return true;
}
void dfs(int x, int y, int k1, int w2) {
	bool t = true, f1 = true;
	if (!k1)t = false; //如果没雷了，这个就肯定不是雷
	for (int i = 0; i < 8; i++) {
		int xx = x + fx[i], yy = y + fx[i + 8];
		if (a[xx][yy] >= '0' && a[xx][yy] <= '9') {
			if (C(xx, yy) == a[xx][yy] - '0')f1 = false;
			if (c1(xx, yy) == a[xx][yy] - '0')t = false;
		}
	}
	if (t || f1)
		if (w2 == 1) { //如果这片区域确定了范围就统计
			if (t) {
				a[x][y] = '+';
				if (k1 - 1 <= w1 && check())ans = (ans + c[w1][k1 - 1]) % p;
				a[x][y] = '.';
			}
			if (f1) {
				a[x][y] = '-';
				if (k1 <= w1 && check())ans = (ans + c[w1][k1]) % p;
				a[x][y] = '.';
			}
		} else { //如果还没确定范围，就往这个区域递归下去
			int ni = 0, nj;
			for (int i = x; i <= n && !ni; i++)
				for (int j = 1; j <= m; j++)
					if ((i != x || j != y) && a[i][j] == '.' && fri(i, j)) {
						ni = i, nj = j;
						break;
					}
			if (t) {
				a[x][y] = '+';
				dfs(ni, nj, k1 - 1, w2 - 1);
				a[x][y] = '.';
			}
			if (f1) {
				a[x][y] = '-';
				dfs(ni, nj, k1, w2 - 1);
				a[x][y] = '.';
			}
		}
}
int main() {
	scanf("%d%d%d", &n, &m, &k);
	for (int i = 1; i <= n; i++) {
		scanf("%s", a[i] + 1);
	}
	//Sure
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (a[i][j] >= '0' && a[i][j] <= '9') {
				vis[i][j] = true;
				q.push({i, j});
			}
		}
	}
	while (!q.empty()) {
		cxk x = q.front();
		vis[x.x][x.y] = false;
		q.pop();
		if (C(x.x, x.y) == a[x.x][x.y] - '0') //如果周围全都是雷
			for (int i = 0; i < 8; i++) {
				int xx = x.x + fx[i], yy = x.y + fx[i + 8];
				if (a[xx][yy] == '.') { //全部标记成雷
					a[xx][yy] = '+';
					k--;
					for (int j = 0; j < 8; j++) {
						int u = xx + fx[j], v = yy + fx[j + 8];
						if (a[u][v] >= '0' && a[u][v] <= '9' && !vis[u][v])q.push({u, v});
					}
				}
			}
		if (c1(x.x, x.y) == a[x.x][x.y] - '0') //如果周围没有雷
			for (int i = 0; i < 8; i++) {
				int xx = x.x + fx[i], yy = x.y + fx[i + 8];
				if (a[xx][yy] == '.') { //那就全都标记非雷
					a[xx][yy] = '-';
					for (int j = 0; j < 8; j++) {
						int u = xx + fx[j], v = yy + fx[j + 8];
						if (a[u][v] >= '0' && a[u][v] <= '9' && !vis[u][v])q.push({u, v});
					}
				}
			}
	}
	//Maybe
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (a[i][j] == '.') {
				w++;//总共的可能是雷的区域个数
				if (!fri(i, j))w1++; //没有限制条件的区域的个数
			}
		}
	}
	for (int i = 0; i <= w; i++) { //求一波组合数
		c[i][0] = 1;
		for (int j = 1; j <= k; j++) {
			c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % p;
		}
	}
	if (w1 == w) {
		printf("%d", c[w1][k]); //如果全都不确定就直接输出C(w1,k)
		return 0;
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (a[i][j] == '.' && fri(i, j)) { //找到一个地方就
				dfs(i, j, k, w - w1); //大法术求解
				printf("%d", ans);
				return 0;
			}
		}
	}
}
