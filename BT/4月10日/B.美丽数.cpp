#include <iostream>
#include <vector>
#include <queue>
using namespace std;


bool a[100010];
int last[100010];
bool vis[100010];
vector<int> e[100010];
int n, start = 0, ans = 0;
inline void bfs(const int&& root, const int&& max_level) {
	static int level, u, step;
	level = 0;
	queue<size_t> q;
	queue<size_t> p;
	vis[root] = 1;
	q.push(root << 16);
	while (q.size() | p.size()) {
		if (q.empty()) {
			swap(q, p);
			level++;
		}
		u = q.front() >> 16;
		step = q.front() & 0xFFFF;
		q.pop();
		if (step > max_level) {
			break;
		}
		for (int v : e[u]) {
			if (vis[v]) continue;
			if (a[v]) {
				ans += step;
				int t = v;
				while (v) {
					bfs(v + 0, level + 0);
					v = last[v];
				}
			} else {
				p.push((v << 16) | (step + 1));
			}
		}
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		if (a[i] & !start) start = i;
	}
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[v].push_back(u);
		e[u].push_back(v);
	}
	bfs(start + 0, n + 1);
	cout << ans << endl;
	return 0;
}
