#include <iostream>
using namespace std;


long long n, k, f;
long long l, r, mid;
long long a[1000010];
bool check() {
	long long ans = 0, j = 0;
	for (long long i = 1; i <= n; i++) {
		while (a[i] - a[j] > mid) j++;
		ans += i - j;
		if (ans >= k) return 1;
	}
	return 0;
}
int main() {
	cin >> n >> k;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
		a[i] += a[i - 1];
	}
	r = a[n];
	while (r - l > 1) {
		mid = (l + r) >> 1;
		if (check()) r = mid;
		else l = mid;
	}
	cout << r << endl;
	return 0;
}
