#include <iostream>
using namespace std;

const int N = 100010;

int n, t;
int w[N];
int f[N], q[N];
bool cheak(int k) {
	f[0] = 0;
	int hh = 0, tt = 0;
	for (int i = 1; i <= n; i++) {
		while (hh <= tt && q[hh] < i - k - 1) hh++;
		f[i] = f[q[hh]] + w[i];
		while (hh <= tt && f[q[tt]] >= f[i]) tt--;
		q[++tt] = i;
	}
	int res = 1e9;
	for (int i = n - k; i <= n; i++) {
		res = min(res, f[i]);
	}
	return res <= t;
}
int main() {
	cin >> n >> t;
	for (int i = 1; i <= n; i++) {
		cin >> w[i];
	}
	int l = 0, r = n;
	while (l < r) {
		int mid = (l + r) >> 1;
		if (cheak(mid)) r = mid;
		else l = mid + 1;
	}
	cout << r << endl;
	return 0;
}

