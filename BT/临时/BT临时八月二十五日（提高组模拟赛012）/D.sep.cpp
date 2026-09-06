#include <iostream>
#include <algorithm>
using namespace std;


int n, ans;
int r, l;
struct big_int {
	bool op; // 0:负数, 1:正数
	unsigned long long n;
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
};
std::istream& operator>>(std::istream& is, big_int& num) {
	long long a;
	is >> a;
	num = {a >= 0, abs(a)};
	return is;
}
std::ostream& operator<<(std::ostream& os, const big_int& num) {
	if (num.op == 0) os << '-';
	os << num.n;
	return os;
}
big_int suma;
big_int sumb;
big_int a[500010], b[500010];
int main() {
//	cout << (big_int{0, 3} > big_int{0, 1}) << endl;
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
//		cin >> a[i];
		scanf("%lld", a + i);
	}
	for (int i = 1; i <= n; i++) {
//		cin >> b[i];
		scanf("%lld", b + i);
	}
	l = 1;
	suma = sumb = big_int{1, 0};
	ans = 0;
	for (int i = 1; i <= n; i++) {
		r = i;
		suma = suma + a[r];
		sumb = sumb + b[r];
		if (suma > big_int{0, 1} && sumb > big_int{0, 1}) {
//			cout << l << " ~ " << r << "\t";
//			cout << suma << " " << sumb << endl;
			ans = max(r - l + 1, ans);
		}
		while (suma - a[l] > big_int{0, 1} && sumb - b[l] > big_int{0, 1}) {
			suma = suma - a[l++];
			sumb = sumb - b[l++];
		}
	}
	printf("%d\n", ans);
	return 0;
}
