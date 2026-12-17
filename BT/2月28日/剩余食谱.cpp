#include <iostream>
#include <vector>
#include <climits>
using namespace std;


long long maxx = LLONG_MAX;
long long maxy = LLONG_MAX;
long long maxn = 0;
vector<long long> q;
vector<long long> a;
vector<long long> b;
int main() {
	int n;
	cin >> n;
	q.resize(n);
	a.resize(n);
	b.resize(n);
	for (int i = 0; i < n; ++i) {
		cin >> q[i];
	}
	for (int i = 0; i < n; ++i) {
		cin >> a[i];
	}
	for (int i = 0; i < n; ++i) {
		cin >> b[i];
	}
	
	for (int i = 0; i < n; ++i) {
		if (a[i] == 0) continue;
		long long x = q[i] / a[i];
		if (x < maxx) {
			maxx = x;
		}
	}
	
	for (long long x = 0; x <= maxx; ++x) {
		for (int i = 0; i < n; ++i) {
			if (b[i] == 0) continue;
			long long r = q[i] - x * a[i];
			long long t = r / b[i];
			if (t < maxy) {
				maxy = t;
			}
		}
		if (maxy < 0) continue;
		long long t = x + maxy;
		if (t > maxn) {
			maxn = t;
		}
	}
	
	cout << maxn << endl;
	return 0;
}
