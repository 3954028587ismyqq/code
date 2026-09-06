#include <iostream>
#include <queue>
using namespace std;

const double EPS = 1e-6;


int n, k;
int a[1010];
int b[1010];
double l, r, mid;
priority_queue<double> pq;
bool check(double x) {
	double sum = 0;
	for (int i = 1; i <= n; i++) pq.push(a[i] - x * b[i]);
	while (pq.size() > k) sum += pq.top(), pq.pop();
	while (pq.size()) pq.pop();
	return sum >= 0;
}
int main() {
	while (cin >> n >> k && (n || k)) {
		for (int i = 1; i <= n; i++) cin >> a[i];
		for (int i = 1; i <= n; i++) cin >> b[i];
		l = 0, r = 1;
		while (l + EPS < r) {
			mid = (l + r) / 2;
			if (check(mid)) {
				l = mid;
			} else {
				r = mid;
			}
//			cout << l << " " << r << endl;
		}
		cout << int(l * 100 + 0.5) << endl;
	}
	return 0;
}
