#include <iostream>
#include <algorithm>
#include <cstring>
using namespace std;


int n, m;
const int MAX_N = 1005;
const int MAX_M = 10005;
struct edge {
	int last, next;
	int len;
} E[MAX_M];
int eid = 1;
int dis[6];
void insert(int u, int v, int len) {
	E[eid].last = u;
	E[eid].next = v;
	E[eid].len = len;
	eid++;
}
int dfs(int i) {
	if (i > n) {
		return 0;
	}
	if (dis[i] != -1) {
		return dis[i];
	}
//	cout << "i:" << i << endl;
	for (int j = 1; j <= m; j++) {
		if (E[j].last == i) {
			dis[i] = max(dis[i], E[j].len + dfs(E[j].next));
			cout << "\t" << j << " " << E[j].len + dfs(E[j].next) << endl;
		}
	}
	return dis[i];
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v, len;
		cin >> u >> v >> len;
		insert(u, v, len);
	}
	memset(dis, -1, sizeof(dis));
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		cout << i << endl;
		ans = max(ans, dfs(i));
	}
	cout << ans << endl;
	return 0;
}
