#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int n;
queue<int> q;
int f[100010];
int siz[100010];
vector<int> e[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	for (int i = 1; i <= n; i++) {
		siz[i] = e[i].size();
		if (siz[i] == 1) {
			q.push(i);
			f[i] = 1;
		}
	}
	while (q.size()) {
		int u = q.front();
		q.pop();
		for (int v : e[u]) {
			siz[v]--;
			if (siz[v] == 1) {
				f[v] = f[u] + 1;
				q.push(v);
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		cout << f[i] << " ";
	}
	return 0;
}

