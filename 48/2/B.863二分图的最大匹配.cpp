#include <iostream>
#include <vector>
using namespace std;

int tim[505];
int rec[505];
int n, m, e, ans;
vector < int > edge[505];
bool dfs(int x, int t) {
	if (tim[x] == t) return false;
	tim[x] = t;
	for (auto y : edge[x]) 
		if (rec[y] == 0 || dfs(rec[y], t)) {
		rec[y] = x;
		return true; 
	}
	return false;
}

int main() {
	cin >> n >> m >> e;
	for (int i = 1; i <= e; i++) {
		int x, y;
		cin >> x >> y;
		edge[x].push_back(y);
	}
	for (int i = 1; i <= n; i++)
		if (dfs(i, i)) ans++;
	cout << ans << endl;
	return 0;
}

