#include <algorithm>
#include <iostream>
#include <vector>
#include <tuple>
using namespace std;
using Edge = tuple<int, int, int>;


int ans;
int n, t;
int fa[100010];
vector<Edge> edge;
int find(int x) {
	if (fa[x] == x) return x;
	return fa[x] = find(fa[x]);
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> t;
		edge.emplace_back(t, 0, i);
	}
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
		for (int j = 1; j <= n; j++) {
			cin >> t;
			if (i < j) {
				edge.emplace_back(t, i, j);
			}
		}
	}
	sort(edge.begin(), edge.end());
	ans = 0;
	for (const Edge& e : edge) {
		auto[w, x, y] = e;
		x = find(x);
		y = find(y);
		if (x != y) {
			fa[x] = y;
			ans += w;
		}
	}
	cout << ans << endl;
	return 0;
}
