#include <iostream>
#include <map>
#include <algorithm>
using namespace std;
int n, k;
struct node {
	long long pos;
	long long val;
} a[1000001];
bool cmp(node x, node y) {
	return x.val < y.val;
}
long long ans = 0, p;
long long now = 0;
map<long long, long long> ma;
int main() {
	cin >> n >> k;
	p = n + 1;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i].val;
		a[i].pos = i;
	}
	sort(a + 1, a + 1 + n, cmp);
	for (long long i = n; i; i--) {
		now += a[i].val + k * (n - i - ma[a[i].val]);
		ma[a[i].val]++;
		if (now > ans) {
			ans = now;
			p = i;
		}
	}
	cout << ans << " " << n - p + 1 << '\n';
	for (long long i = p; i <= n; i++) {
		cout << a[i].pos << " ";
	}
	return 0;
}

