#include <cstring>
#include <iostream>
#include <algorithm>
#include <unordered_map>
using namespace std;


int a[100010];
vector<int> primes;
int q, n, lm, m = 1;
bool is_prime[1000010];
int main() {
	memset(is_prime, true, sizeof(is_prime));
	is_prime[0] = is_prime[1] = false;
	for (int i = 2; i <= 1e6; ++i) {
		if (is_prime[i]) {
			primes.push_back(i); // 收集素数
		}
		for (int p : primes) {
			if (i * p > n) break;
			is_prime[i * p] = false; // 标记合数
			if (i % p == 0) break;   // 关键优化：保证只被最小质因数筛除
		}
	}
	cin >> q;
	while (q--) {
		cin >> n >> m;
		bool f = 1, f2 = 1;
		unsigned long long sum = 1;
		int gcd = a[1], maxn = a[1];
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
			sum = sum * a[i] / __gcd(sum, (unsigned long long)a[i]);
			if ((a[i] & 1) != (a[1] & 1)) f2 = 0;
			if (i > 1) {
				if (a[i] != a[i - 1]) f = 0;
				gcd = __gcd(gcd, a[i]);
				maxn = max(maxn, a[i]);
			}
		}
		if (f) { // 已经相等
			cout << 0 << endl;
		} else if (m == 2 && !f2) {
			// t只能为2且数组中有奇数有偶数
			cout << -1 << endl;
		} else if (gcd >= 2) {
			// 如果所有数都有共同的真因子
			cout << 1 << endl;
		} else if (*lower_bound(primes.begin(), primes.end(), maxn) <= m) {
			// 如果第一个大于最大值的质数(与所有数互质)<=m
			cout << 1 << endl;
		} else {
			bool f = 1;
			// 从最大可行的质数开始往回移
			for (auto i = lower_bound(primes.begin(), primes.end(), m) - 1; i >= primes.begin(); i--) {
				// 如果与所有数都互质
				if (__gcd(sum, (unsigned long long)*i) == 1) {
					f = 0;
					break;
				}
			}
			if (f) {
				//  第一次分两份, 第二次统一为1
				cout << 2 << endl;
			} else {
				cout << 1 << endl;
			}
		}
	}
	return 0;
}
/*
O(q * 2e7)

*/
