#include <iostream>
using namespace std;

const int64_t mod = 1000000007;


int64_t ans;
int64_t l, r;
int64_t x, y, k;
int64_t n, m, op;
int64_t a[500010];
int64_t b[500010];
int64_t c[500010];
void print(auto* a, auto * b) {
	printf("\033[31m");
	for (auto* it = a; it != b; it++) {
		cout << *it << " ";
	}
	printf("\n\033[0m");
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) {
		cin >> b[i];
		c[i] = b[i] - b[i - 1];
	}
//	print(a + 1, a + n + 1);
//	print(b + 1, b + n + 1);
//	print(c + 1, c + n + 1);
	while (m--) {
		int l, r, k;
		cin >> l >> r >> k;
		c[l] += k, c[r + 1] -= k;
		ans = 0;
		for (int i = 1; i <= n; i++) b[i] = b[i - 1] + c[i];
		for (int l = 1; l <= n; l++) {
			for (int r = l; r <= n; r++) {
				int64_t t1, t2;
				t1 = t2 = 0;
				for (int i = l; i <= r; i++) {
					t1 = (t1 + a[i]) % mod;
					t2 = (t2 + b[i]) % mod;
				}
				ans = ((ans + t1 * t2 % mod) % mod + mod) % mod;
			}
		}
		cout << ans << endl;
	}
	return 0;
}
