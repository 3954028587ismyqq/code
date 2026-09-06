#include <iostream>
#include <cstdio>
#include <cstring>
#include <cmath>
using namespace std;
const int mmax = 210;
double mat[mmax][mmax];
double dis[mmax];
bool vis[mmax];
int pre[mmax];
int n;
//没优化之前的dij算法
void dij(int st) {
	//初始化
	for (int i = 1; i <= n; ++i) {
		//把pre所有值变成-1，表示结束
		pre[i] = -1;
		//做dij之前所有值都设置成正无穷
		dis[i] = 1e20;
		//这个点是否已经变绿是否做过
		vis[i] = 0;
	}
	dis[st] = 0;
	for (int i = 0; i < n; ++i) {
		int mink = -1;
		double tmp = 1e20;
		for (int j = 1; j <= n; ++j) {
			if (!vis[j] && dis[j] <= tmp) {
				tmp = dis[j];
				mink = j;
			}
		}
		if (mink == -1) {
			return;
		}
		vis[mink] = 1;
		for (int j = 1; j <= n; ++j) {
			if (!vis[j] && dis[j] > dis[mink] + mat[mink][j]) {
				pre[j] = mink;//用pre记录当前点mink到j的路径是最小的
				dis[j] = dis[mink] + mat[mink][j];
			}
		}
	}
}
int x[mmax], y[mmax];
int pp[mmax];
//计算坐标中，两点间距离，勾股定理
double distance(int i, int j) {
	return sqrt((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j]));
}

int main() {
	// 快速读入和输出，适用于大数据（数据>5w）时候
	ios_base::sync_with_stdio(0);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int m;
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		cin >> x[i] >> y[i];
	}
	//把存最短路和次短路的mat数组变成无穷大
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) {
			mat[i][j] = 1e20;
		}
	}
	while (m--) {
		int u, v;
		cin >> u >> v;
		//每个点之间的距离值
		mat[u][v] = mat[v][u] = distance(u, v);
	}
	dij(1);//先走一次dij
	//如果到n的最短路是无穷大，则没有次短路，输出-1结束程序
	if (dis[n] >= 1e20) {
		cout << "-1" << endl;
		return 0;
	}
	for (int i = 1; i <= n; ++i) {
		pp[i] = pre[i];//把第一次跑的pre保存起来
	}
	double ans = 1e20;
	int now = n;//从终点出发每次删除一条边，然后查看删除这条边的dijkstar结果
	while (pp[now] + 1) {
		//把这条边设置成无穷大，表示这边没有通道
		mat[now][pp[now]] = mat[pp[now]][now] = 1e20;
		dij(1);
		ans = min(ans, dis[n]);
		//把之前设置成无穷大的边，再重新设置成原来的
		mat[now][pp[now]] = mat[pp[now]][now] = distance(now, pp[now]);
		//继续下一组
		now = pp[now];
	}
	if (ans >= 1e20) {
		cout << -1 << endl;
		return 0;
	}
	printf("%.2lf\n", ans);
	return 0;
}
