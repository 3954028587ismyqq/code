#include <iostream>
using namespace std;


int t, n, m;
int fa[30];
int degree[30];
int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
bool iseulerian(int m) {
	int cnt = 0;
	if (m == 0) return false;
	for (int i = 0; i <= 26; i++) {
		if (degree[i] % 2 != 0) {
			cnt++;
		}
	}
	return (cnt == 2 || cnt == 0);
}
int main() {
	cin >> t;
	while (t--) {
		cin >> m;
		for (int i = 0; i <= 26; i++) {
			degree[i] = 0;
			fa[i] = i;
		}
		int cnt = 0;
		for (int i = 0; i < m; i++) {
			string s;
			int u, v;
			cin >> s;
			u = s[0] - 'a';
			v = s[s.size() - 1] - 'a';
			if (!degree[u]) n++;
			if (!degree[v]) n++;
			degree[u]++;
			degree[v]++;
			u = find(u);
			v = find(v);
			if (u != v) {
				fa[u] = v;
				cnt++;
			}
		}
		if (cnt == n - 1 && iseulerian(m)) {
			cout << 1 << endl;
		} else {
			cout << 0 << endl;
		}
}
	return 0;
}

