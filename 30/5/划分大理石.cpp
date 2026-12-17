#include <cstring>
#include <iostream>
using namespace std;


int sum, m, n;
int a[10];
int v[60010];
bool f[60010];
int main() {
	while (true) {
		sum = 0;
		for (int i = 1; i <= 6; i++) {
			cin >> a[i];
			sum += a[i] * i;
		}
		if (!sum) break;
		if (sum % 2 != 0) {
			cout << "Can't" << endl;
			continue;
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
		memset(f, 0, sizeof(f));
		f[0] = 1;
		for (int i = 1; i <= n; i++) {
			for (int j = m; j >= v[i]; j--) {
				f[j] |= f[j - v[i]];
			}
		}
		cout << (f[m] ? "Can" : "Can't") << endl;
	}
	return 0;
}
