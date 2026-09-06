#include <iostream>
#include <vector>
using namespace std;


int n, t;
int cnt, m;
int in[110];
bool vis[110];
vector<int> e[110];
void dfs(int u) {
	m--;
	vis[u] = 1;
	for (int v : e[u]) {
		if (!vis[v]) {
			dfs(v);
		}
	}
}
int main() {
	cin >> n;
	m = n;
	for (int i = 1; i <= n; i++) {
		while (cin >> t && t) {
			e[i].push_back(t);
			in[t]++;
		}
	}
	int a, b;
	a = b = 0;
	for (int i = 1; i <= n; i++) {
		if (in[i] == 0) {
			a++;
			cnt++;
			dfs(i);
		}
		if (e[i].empty()) b++;
	}
	for (int i = 1; i <= n && m; i++) {
		if (!vis[i]) {
			cnt++;
			dfs(i);
		}
	}
	cout << cnt << endl << max(a, b) << endl;
	return 0;
}
/*
25
11 10 6 5 13 14 18 0
22 0
1 0
5 0
11 1 21 6 13 19 14 23 25 8 4 0
21 14 5 17 22 10 16 0
12 23 14 21 16 24 19 9 13 0
22 7 13 24 18 14 10 0
4 19 11 0
0
22 6 15 1 9 23 21 8 24 0
7 1 8 15 5 17 24 4 11 0
0
23 5 19 6 0
10 17 21 2 22 0
1 6 12 0
0
25 14 3 22 4 0
13 24 14 25 7 10 11 0
12 25 5 0
23 5 4 24 9 14 20 17 6 12 0
0
20 21 0
23 10 21 2 1 13 14 16 7 25 0
5 2 10 4 0
*/
