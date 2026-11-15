#include <iostream>
#include <numeric>
#include <array>
#include <climits>
using namespace std;

const int64_t N = 134164; // 稍微开大一点，防边界
constexpr auto init_p() {
	int64_t pc = 0;
	array<int64_t, N> p{};
	array<bool, N> vis{};
	for (int64_t i = 2; i < N; i++) {
		if (!vis[i]) p[++pc] = i;
		for (int64_t j = 1; j <= pc && i < N / p[j]; j++) {
			vis[i * p[j]] = 1;
			if (i % p[j] == 0) break;
		}
	}
	return p;
}

const auto p = init_p();

// 极致防溢出快速幂
inline int64_t qmi(int64_t x, int64_t p, int64_t mod) {
	int64_t res = 1 % mod;
	x %= mod;
	while (p) {
		if (p & 1) res = ((__int128)res * x) % mod;
		x = ((__int128)x * x) % mod;
		p >>= 1;
	}
	return res;
}

int main() {
	// I/O 优化
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	
	int64_t t = 0, l;
	while (cin >> l && l) {
		t++;
		l = 9 * l / gcd(l, 8);
		
		if (gcd(l, 10) != 1) {
			printf("Case %lld: 0\n", t);
			continue;
		}
		
		int64_t c = l;
		int64_t o = 1;
		
		// 分解质因数求欧拉函数 φ(c)
		for (int64_t i = 1; p[i] && p[i] <= l / p[i]; i++) {
			int64_t a = 0;
			while (l % p[i] == 0) {
				l /= p[i];
				a++;
			}
			if (a) {
				int64_t cur = 1;
				for (int64_t j = 1; j < a; j++) cur *= p[i];
				o *= cur * (p[i] - 1);
			}
		}
		if (l > 1) o *= l - 1;
		
		int64_t res = LLONG_MAX;
		
		// 找最小阶
		for (int64_t i = 1; i <= o / i; i++) {
			if (o % i == 0) {
				if (qmi(10, i, c) == 1) res = min(res, i);
				if (qmi(10, o / i, c) == 1) res = min(res, o / i);
			}
		}
		
		printf("Case %lld: %lld\n", t, res);
	}
	return 0;
}
