#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
vector<int> v[100010];
vector<int> id[100010];
int tree[100010];
int a[100010];
int ans[100010];
int n, m;
int ta;
int tb;
int lowbit(int x) {
	return x & -x;
}
void update(int x, int v) {
	for (int i = x; i < 100010; i += lowbit(i)) {
		tree[i] += v;
	}
}
int get(int x) {
	int ret = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		ret += tree[i];
	}
	return ret;
}
int main() {
	scanf("%d %d", &n, &m);
	for (int i = 0; i < n; ++i) {
		scanf("%d", &a[i]);
	}
	int tot = 0;
	for (int i = 0; i < m; ++i) {
		scanf("%d %d", &ta, &tb);
		v[ta].push_back(tb);
		id[ta].push_back(tot);
		tot++;
	}
	for (int i = 1; i <= n; ++i) {
		update(a[i-1], 1);
		for (size_t j = 0; j < v[i].size(); ++j) {
			ans[id[i][j]] = get(v[i][j]);
		}
	}
	for (int i = 0; i < m; ++i) {
		printf("%d\n", ans[i]);
	}
	return 0;
}


