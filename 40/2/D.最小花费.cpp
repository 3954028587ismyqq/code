#include<iostream>
#include<cstdio>
#include<string>
using namespace std;


const int INF = 0x3f3f3f3f;

int n, m;
int s, e;
double d[2010][2010];
double dist[2010];
void dijkstra() {
	bool st[2010] = {0};
	dist[s] = 1;
	for (int i = 1; i <= n; i++) {
		int ver = -1;
		for (int j = 1; j <= n; j++)
			if (!st[j] && (ver == -1 || dist[j] > dist[ver])) ver = j;
		st[ver] = true;
		for (int j = 1; j <= n; j++) dist[j] = max(dist[j], dist[ver] * d[ver][j]);
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int a, b;
		double w;
		cin >> a >> b >> w;
		double t = (100.0 - w) / 100;
		d[a][b] = d[b][a] = max(d[a][b], t);
	}
	cin >> s >> e;
	dijkstra();
	printf("%.8f\n", 100 / dist[e]);
	return 0;
}

