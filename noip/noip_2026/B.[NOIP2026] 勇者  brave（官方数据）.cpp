#include <algorithm>
#include <iostream>
#include <cmath>
using namespace std;


int64_t c, t;
int64_t n, q;
int64_t a[500010];
int64_t x[500010];
int64_t qzh[500010];
int64_t st[21][500010];
int64_t qry(int64_t l, int64_t r) {
	return max(st[(int64_t)log(r - l + 1)][l], st[(int64_t)log(r - l + 1)][r - (1 << (int64_t)log(r - l + 1)) + 1]);
}
int64_t nxt[500010], pre[500010];
void solve() {
	cin >> n >> q;
	for (int64_t i = 1; i <= n; i++) {
		cin >> a[i];
		st[0][i] = a[i];
		qzh[i] = qzh[i - 1] + a[i];
	}
	a[0] = INT64_MAX;
	a[n + 1] = INT64_MAX;
	st[0][0] = INT64_MAX;
	st[0][n + 1] = INT64_MAX;
	for (int64_t i = 1; i <= n; i++) {
		cin >> x[i];
	}
	for (int64_t j = 1; j <= 19; j++) {
	
		for (int64_t i = 0; i + (1 << j) - 1 <= n + 1; i++) {
	
			st[j][i] = max(st[j - 1][i], st[j - 1][i + (1 << (j - 1))]);
		}
	}
	for (int64_t i = 1; i <= n; i++) {
		int64_t l = i + 1, r = n + 1;
		while (l < r) {
			int64_t mid = (l + r) >> 1;
			if (qry(i + 1, mid) > 2 * a[i]) {
				r = mid;
			} else {
				l = mid + 1;
			}
		}
		nxt[i] = r;
		l = 0, r = i - 1;
		while (l < r) {
			int64_t mid = (l + r + 1) >> 1;
			if (qry(mid, i - 1) > 2 * a[i]) {
				l = mid;
			} else {
				r = mid - 1;
			}
		}
		pre[i] = l;
	}
	while (q--) {
		int64_t b, y, d;
		cin >> b >> y >> d;
		bool op = 1;
		int64_t l = upper_bound(x + 1, x + 1 + n, y) - x;
		int64_t r = l - 1;
		while (1) {
			if (op) {
				int64_t L = r + 1;
				int64_t R = n + 1;
				if (l <= r) {
					R = nxt[r];
				} else {
					while (L < R) {
						int64_t mid = (L + R) >> 1;
						if (qry(r + 1, mid) > b) {
							R = mid;
						} else {
							L = mid + 1;
						}
					}
				}
				if (R == n + 1 || x[R] > d + y) {
					y += d;
					int64_t flc = upper_bound(x + 1, x + 1 + n, y) - x;
					b += max((int64_t)0, qzh[flc - 1] - qzh[r]);
					break;
				}
				d -= x[R] - y;
				y = x[R];
				b += qzh[R - 1] - qzh[r];
				r = R - 1;
				if (b < a[R]) {
					op ^= 1;
				} else {
					b += a[R];
					r++;
					R++;
				}
				if (!op && b < a[l - 1]) {
					break;
				}
			} else {
				int64_t L = 0;
				int64_t R = l - 1;
				if (l <= r) {
					L = pre[l];
				} else {
					while (L < R) {
						int64_t mid = (L + R + 1) >> 1;
						if (qry(mid, l - 1) > b) {
							L = mid;
						} else {
							R = mid - 1;
						}
					}
				}
				if (L == 0 || x[L] < y - d) {
					y -= d;
					int64_t flc = lower_bound(x + 1, x + 1 + n, y) - x - 1;
					b += max((int64_t)0, qzh[l - 1] - qzh[flc]);
					break;
				}
				d -= y - x[L];
				y = x[L];
				b += qzh[l - 1] - qzh[L];
				l = L + 1;
				if (b < a[L]) {
					op ^= 1;
				} else {
					b += a[L];
					l--;
					L--;
				}
				if (op && b < a[r + 1]) {
					break;
				}
			}
		}
		cout << b << ' ';
	}
	cout << '\n';
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> c >> t;
	while (t--) solve();
	return 0;
}
