#include <algorithm>
#include <iostream>
using namespace std;


int n, t;
int f[500010];
int l[500010];
int minn, x, y;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> t;
		f[t + i]++;
		l[t + i] = max(l[t + i], t - i);
	}
	for (int i = 1; i <= n; i++) {
		if (f[i] > minn) {
			minn = f[i];
			x = i - l[i];
			y = i + l[i];
		}
		if (f[i] == minn && i - l[i] < x) {
			x = i - l[i];
			y = i + l[i];
		}
	}
	cout << x << " " << y << endl;
	return 0;
}
