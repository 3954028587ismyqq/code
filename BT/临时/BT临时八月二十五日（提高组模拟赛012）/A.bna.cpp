#include <queue>
#include <iostream>
#include <algorithm>
using namespace std;


long long t;
long long n, m, x, k, sum = 0;
priority_queue<long long> l, r;
void add(long long v) {
	l.push(v);
	if (l.size() >= k) {
		r.push(l.top());
		sum += l.top();
		l.pop();
	}
	if (r.size() > x) {
		sum -= r.top();
		r.pop();
	}
}
int main() {
	scanf("%lld%lld%lld%lld", &n, &m, &x, &k);
//	cin >> n >> m >> x >> k;
	for (long long i = 1; i <= n; i++) {
		scanf("%d", &t);
//		cin >> t;
		add(t);
	}
	printf("%lld\n", sum);
//	cout << sum << endl;
	for (long long i = 1; i <= m; i++) {
		scanf("%lld", &t);
//		cin >> t;
		add(t);
		printf("%lld\n", sum);
//		cout << sum << endl;
	}
	return 0;
}
