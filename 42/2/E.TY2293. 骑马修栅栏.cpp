#include <iostream>
#include <stack>
using namespace std;


int m;
int u, v;
int d[510];
stack<int> s;
bool g[510][510];
void dfs(int u) {
	for (int i = 1; i <= 500; i++) {
		if (g[u][i]) {
			g[u][i] = g[i][u] = 0;
			dfs(i);
		}
	}
	s.push(u);
}
int main() {
	cin >> m;
	while (m--) {
		cin >> u >> v;
		g[u][v] = g[v][u] = 1;
		d[u]++;
		d[v]++;
	}
	int start = 1;
	while (!d[start]) start++;
	for (int i = 1; i <= 500; i++) {
		if (d[i] % 2 == 1) {
			start = i;
			break;
		}
	}
	dfs(start);
	while (s.size()) {
		cout << s.top() << endl;
		s.pop();
	}
	return 0;
}
