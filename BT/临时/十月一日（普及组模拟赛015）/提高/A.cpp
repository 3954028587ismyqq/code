#include <iostream>
using namespace std;


int n, t, f = 1;
int x[100010];
int y[100010];
int z[100010];
int main() {
	cin >> n >> t;
	for (int i = 1; i <= n; i++) {
		cin >> x[i] >> y[i] >> z[i];
		if (z[i] != 0) f = 0;
	}
	int sum = 0;
	for (int i = 1; i <= n; i++) {
		if (z[i] == 0) {
			sum += t / (x[i] + y[i]) * y[i] + max(t % (x[i] + y[i]) - x[i], 0);
		} else {
			int a = x[i], b = t;
			bool f = false;
			while (b --> 0) {
				if (f) sum++;
				a--;
				if (a == 0) {
					if (f) {
						f = 0;
						a = x[i];
					} else {
						f = 1;
						a = y[i];
					}
				}
			}
		}
	}
	cout << sum << endl;
	return 0;
}
