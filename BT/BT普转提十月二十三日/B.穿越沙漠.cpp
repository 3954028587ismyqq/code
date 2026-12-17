#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int tot;
int n, m, q;
int a[100010];
bool h[100010];
bool col[100010];
vector<int> e[100010];
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for (int i = 1; i <= n; i++) {
		if (!a[i]) {
			tot++;
			queue<int> q;
			a[i] = tot;
			q.push(i);
			while (q.size()) {
				int u = q.front();
				q.pop();
				for (int v : e[u]) {
					if (a[v]) {
						if (col[v] == col[u]) {
							h[a[u]] = 1;
						}
						continue;
					}
					col[v] = !col[u];
					a[v] = tot;
					q.push(v);
				}
			}
		}
	}
	cin >> q;
	while (q--) {
		int u, v, p, q;
		cin >> u >> v >> p >> q;
		if (a[u] == a[v]) {
			if (h[a[u]]) {
				cout << "yes\n";
			} else {
				cout << ((p ^ q) == (col[u] ^ col[v]) ? "yes" : "no") << "\n";
			}
		} else {
			cout << "no\n";
		}
	}
	return 0;
}
