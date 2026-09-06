#include <cstring>
#include <iostream>
using namespace std;


int sum, m, n;
int a[10];
int v[60010];
bool f[60010];
int main() {
	sum = 0;
	for (int i = 1; i <= 6; i++) {
		cin >> a[i];
		sum += a[i] * i;
	}
	if (sum % 2 != 0) {
		cout << "Can't be divided." << endl;
		return 0;
	}
	m = sum / 2;
	n = 0;
	for (int i = 1; i <= 6; i++) {
		int s = 1;
		while (s <= a[i]) {
			n++;
			v[n] = s * i;
			a[i] -= s;
			s *= 2;
		}
		if (a[i]) {
			n++;
			v[n] = a[i] * i;
		}
	}
	f[0] = 1;
	for (int i = 1; i <= n; i++) {
		for (int j = m; j >= v[i]; j--) {
			f[j] |= f[j - v[i]];
		}
	}
	cout << (f[m] ? "Can be divided." :  "Can't be divided.") << endl;
	return 0;
}

