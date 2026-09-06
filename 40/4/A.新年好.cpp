#include<bits/stdc++.h>
#define x first
#define y second
using namespace std;
const int N = 50010, M = 2e5 + 10;
const int INF =  0x3f3f3f3f;
typedef pair<int, int > PII;

int n, m;
int source[6];//存abcde亲戚的编号
bool st[N];
// 以前的dist[i]是指从1号点出发，到其它点的最短路
// 现在的dist[1-5][N]，是指从0-5号点出发，到N号点的最短路
int h[N], e[M], ne[M], w[M], idx;
int dist[6][N];//

void add(int a, int b, int c) {
	e[idx] = b, w[idx] = c, ne[idx] = h[a], h[a] = idx ++;
}

void dijkstra(int start, int dist[]) {
	memset(dist, 0x3f, 4 * N); // int 4个字节，所以大小是4*N
	memset(st, 0, sizeof st);
	dist[start] = 0;
	priority_queue<PII, vector<PII>, greater<PII>> heap;
	heap.push({0, start}); // 距离，点
	
	while (heap.size()) {
		auto t = heap.top();
		heap.pop();
		int ver = t.y, distance = t.x;
		if (st[ver]) continue;
		st[ver] = true;
		
		for (int i = h[ver]; ~i; i = ne[i]) {
			int j = e[i];
			if (dist[j] > distance + w[i]) {
				dist[j] = distance + w[i];
				heap.push({dist[j], j});
			}
		}
	}
}

// 枚举每种拜访次序，求出最小距离
// 拜访了u个人，自己是第1个人；当前起点是source[start]，当前走过的距离是distance
int dfs(int u, int start, int distance) {
	// u== 6表示：拜访完5个亲戚，此时返回最短路
	if ( u == 6) return distance;
	// res存距离最短的分支
	int res = INF;
	for (int i = 1; i <= 5; i ++)
		if (!st[i]) {
		int next = source[i]; // 走亲戚i
		st[i] = true;//标志已经用过这个点i
		// 直接去dij算法计算得到的dist[][]，可以马上得到对应答案
		res = min(res, dfs(u + 1, i, dist[start][next] + distance));
		st[i] = false;//回溯
	}
	return res;
}

int main() {
	cin >> n >> m;
	memset(h, -1, sizeof h);
	source[0] = 1; //下面的i=0就是等于sorce[0]=1
	for (int i = 1; i <= 5; i ++) cin >> source[i];
	
	while (m --) {
		int x, y, t;
		cin >> x >> y >> t;
		add(y, x, t);
		add(x, y, t);
	}
	// 6个点，分别求最短路，包括i=0就是等于sorce[0]=1,
	for (int i = 0; i < 6; i ++) dijkstra(source[i], dist[i]);
	// dist[i] 这里传入的是二维数组中的其中一维
	// dist[i] []第二维，dis[i][j]是点i到其它点j的距离
	/*
	1. 共有6个人，起点是自己：第1个人
	2. 当前是source[0]：佳佳
	3. 当前走过的距离是0
	 */
	memset(st, 0, sizeof st);
	printf("%d\n", dfs(1, 0, 0));
}

