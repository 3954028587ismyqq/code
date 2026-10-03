#include <unordered_map>
#include <iostream>
#include <array>
using namespace std;


constexpr inline auto init_p() -> array<size_t, 100010> {
	size_t m = 0;
	array<bool, 100010> vis{};
	array<size_t, 100010> p{};
	for (size_t i = 2; i <= 100000; i++) {
		if (!vis[i]) p[++m] = i;
		for (size_t j = 1; p[j] && i <= 100000 / p[j]; j++) {
			vis[i * p[j]] = 1;
			if (i % p[j] == 0) break;
		}
	}
	return p;
}
constexpr auto p = init_p();
inline auto init_cnt() -> array<size_t, 100010> {
	array<size_t, 100010> cnt{};
	for (int i = 1; p[i]; i++) {
		for (int j = 1; p[i] + p[j] <= 100000 && p[j]; j++) {
			cnt[p[j] + p[i]]++;
		}
	}
	return cnt;
}
size_t t, n, a, b;
auto cnt = init_cnt();
int main() {
	scanf("%zu", &t);
	for (size_t i = 1; i <= t; i++) {
		scanf("%zu", &a);
		b = 0;
		for (size_t j = 4; j <= a; j++) {
//			if (j == 4) {
//				printf("{%d, %d}\n{%d, %d}", j, cnt[j], a - j, cnt[a - j]);
//			}
			b += cnt[j] * cnt[a - j];
		}
		printf("%zu\n", b);
	}
	return 0;
}
