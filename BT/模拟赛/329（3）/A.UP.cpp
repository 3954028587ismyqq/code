#include <iostream>
#include <cmath>
using namespace std;


int n, m, x;
int l, r, t;
int a[100010];
int cnt[100010];
int f_[2000010][25] = {};
int f(const int& x, const int& t) {
	if (f_[x][t]) return f_[x][t];
	if (t == 0) return f_[x][t] = x + log2(x);
	else return f_[x][t] = f(f(x, t - 1), t - 1);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= m; i++) {
		cin >> l >> r;
		cnt[l]++, cnt[r + 1]--;
	}
	for (int i = 1; i <= n; i++) {
		cnt[i] += cnt[i - 1];
		x = cnt[i], t = a[i];
		while (x) {
			t = f(t, (int)log2(x & -x));
			x -= x & -x;
		}
		cout << t << " ";
	}
	return 0;
}
