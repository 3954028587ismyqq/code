#include <iostream>
#include <algorithm>
using namespace std;


int n, ans, l;
struct big_int { // 高精度
	bool op; // 0:负数, 1:正数
	unsigned long long n;
	big_int() = default;
	big_int(const big_int&) = default;
	big_int(bool a, uint64_t b): op(a), n(b){}
	big_int(int64_t num): op(num >= 0), n(abs(num)){}
	big_int operator+(const big_int& b) const {
		if (op == b.op ) return {op, n + b.n};
		if (op == 0 && b.op == 1) {
			return (n > b.n) ? big_int{1, n - b.n} :
			big_int{0, b.n - n};
		} else {
			return (b.n > n) ? big_int{1, b.n - n} :
			big_int{0, n - b.n};
		}
	}
	big_int operator-(const big_int& b) const {
		return (*this) + big_int{!b.op, b.n};
	}
	bool operator==(const big_int& b) const {
		return op == b.op && n == b.n;
	}
	bool operator<(const big_int& b) const {
		if (op != b.op) return op < b.op;
		return (op ? (n < b.n) : !(n < b.n));
	}
	bool operator>(const big_int& b) const {
		return b < (*this);
	}
	inline void read() {
		long long a;
		scanf("%lld", &a);
		(*this) = a;
	}
};
big_int suma;
big_int sumb;
big_int a[500010], b[500010];
int main() {
//	freopen("test.in", "r", stdin);
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		a[i].read();
	}
	for (int i = 1; i <= n; i++) {
		b[i].read();
	}
	l = 1;
	ans = 0;
	suma = sumb = 0;
	for (int i = 1; i <= n; i++) {
		suma = suma + a[i];
		sumb = sumb + b[i];
		if (suma > -1 && sumb > -1) {
			ans = max(i - l + 1, ans);
		}
		while (suma - a[l] > -1 && sumb - b[l] > -1) {
			suma = suma - a[l++];
			sumb = sumb - b[l++];
		}
	}
	printf("%d\n", ans);
	return 0;
}
