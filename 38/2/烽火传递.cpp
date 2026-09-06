#include <iostream>
using namespace std;

const long long N = 100010;

long long n, m, hh = 0, tt = 0;
long long w[N];
long long f[N];
long long q[N];
int main() {
	cin >> n >> m;
	for (long long i = 1; i <= n; i++) {
		cin >> w[i];
	}
	f[0] = 0;
	for (long long i = 1; i <= n; i++) {
		while (hh <= tt && q[hh] < i - m) hh++;
		f[i] = f[q[hh]] + w[i];
		while (hh <= tt && f[q[tt]] >= f[i]) tt--;
		q[++tt] = i;
	}
	long long res = 1e9;
	for (long long i = n - m + 1; i <= n; i++) {
		res = min(res, f[i]);
	}
	cout << res << endl;
	return 0;
}
