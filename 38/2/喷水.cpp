#include <iostream>
using namespace std;
const int N = 1000010;


int hh = 1, tt = 1;
int n, l, a, b;
int w[N], f[N], q[N];
int main() {
	cin >> n >> l >> a >> b;
	for (int i = 1; i <= n; i++) {
		int l, r;
		cin >> l >> r;
		w[l + 1]++;
		w[r]--;
	}
	for (int i = 1; i <= l; i++) {
		w[i] += w[i - 1];
		f[i] = 1e9;
	}
	for (int i = a << 1; i <= l; i++) {
		while (hh < tt && q[hh] < i - 2 * b) hh++;
		while (hh < tt && f[q[tt - 1]] >= f[i - 2 * a]) tt--;
		q[tt++] = i - 2 * a;
		if (f[q[hh]] != 1e9 && !w[i]) {
			f[i] = f[q[hh]] + 1;
		}
	}
	if (f[l] == 1e9) f[l] = -1;
	cout << f[l] << endl;
	return 0;
}
