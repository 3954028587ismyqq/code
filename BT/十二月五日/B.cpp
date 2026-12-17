#include <iostream>
#include <algorithm>
using namespace std;

const int MAXN = 30005;
int tree[MAXN];
struct Plan {
	int x, y, k;
	bool operator<(const Plan& other) const {
		return y < other.y;
	}
};
Plan plans[MAXN];

// 计算lowbit
int lowbit(int x) {
	return x & -x;
}

// 单点更新，将第x个位置加上v
void update(int x, int v) {
	for (int i = x; i < MAXN; i += lowbit(i)) {
		tree[i] += v;
	}
}

// 区间求和，求前x个位置的和
int query(int x) {
	int sum = 0;
	for (int i = x; i > 0; i -= lowbit(i)) {
		sum += tree[i];
	}
	return sum;
}

int main() {
	int n, m;
	cin >> n >> m;
	for (int i = 0; i < m; ++i) {
		cin >> plans[i].x >> plans[i].y >> plans[i].k;
	}
	sort(plans, plans + m);
	int ans = 0;
	for (int i = 0; i < m; ++i) {
		int need = max(0, plans[i].k - (query(plans[i].y) - query(plans[i].x - 1)));
		for (int j = plans[i].y; j >= plans[i].x && need > 0; --j) {
			if (query(j) - query(j - 1) == 0) {
				update(j, 1);
				ans++;
				need--;
			}
		}
	}
	cout << ans << endl;
	return 0;
}

