#include <iostream>
#include <vector>
#include <queue>
using namespace std;
const int N = 310;


int a[N];
int ans = 1;
int n, m, s;
queue<int> q;
int level[N];
int indegree[N];
vector<int> g[N];
void topo() {
	for (int i = 1; i <= n; i++) {
		if (indegree[i] == 0) {
			q.push(i);
			level[i] = 1;
		}
	}
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (const int& v : g[u]) {
			indegree[v]--;
			level[v] = max(level[v], level[u] + 1);
			if (indegree[v] == 0) {
				q.push(v);
				ans = max(level[v], ans);
			}
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		if (!cin >> s) break;
		cin >> s;
		for (int j = 1; j <= s; j++) {
			cin >> a[j];
		}
		int cnt = 1;
		for (int t = a[1]; t <= a[s]; t++) {
			if (t != a[cnt]) {
				for (int j = 1; j <= s; j++) {
					g[t].push_back(a[j]);
					indegree[a[j]]++;
				}
			} else {
				cnt++;
			}
		}
//		for (int i = 1; i <= n; i++) {
//			for (int j : g[i]) {
//				cout << i << " " << j << endl;
//			}
//		}
	}
	topo();
	for (int i = 1; i <= n; i++) {
		ans = max(ans, level[i]);
	}
	cout << ans << endl;
	return 0;
}
/*
11 5
1 7 
1 3 
*/
