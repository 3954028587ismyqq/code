#include <iostream>
using namespace std;

const long long N = 100010;

long long n, m, hh = 0, tt = 0;
long long sum[N];
long long f[N], q[N];
int g(int x) {
	return (x == 0 ? 0 : f[x - 1] - sum[x]);
}
int main() {
	cin >> n >> m;
	for (long long i = 1; i <= n; i++) {
		cin >> sum[i];
		sum[i] += sum[i - 1];
	}
	for (long long i = 1; i <= n; i++) {
		while (hh <= tt && q[hh] < i - m) hh++;
		f[i] = max(f[i - 1], g(q[hh]) + sum[i]);
		while (hh <= tt && g(q[tt]) <= g(i)) tt--;
		q[++tt] = i;
	}
	cout << f[n] << endl;
	return 0;
}
