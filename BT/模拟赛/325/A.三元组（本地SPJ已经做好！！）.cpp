#include <algorithm>
#include <iostream>
#include <numeric>
using namespace std;


int n;
int a[1000010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + n + 1);
	for (int i = 1; i <= n - 2; i++) {
		for (int j = i + 1; j <= n - 1; j++) {
			for (int k = j + 1; k <= n; k++) {
				if (i * n >= 5e7) {
					cout << "-1 -1 -1";
					return 0;
				}
				int x, y, z, t;
				x = gcd(a[i], a[j]);
				y = gcd(a[i], a[k]);
				z = gcd(a[j], a[k]);
				t = gcd(x, y);
				if (x == y && y == z && z == 1) {
					cout << i << " " << j << " " << k;
					return 0;
				}
				if (t == 1) {
					if (x != 1 || y != 1 || z != 1) {
						cout << i << " " << j << " " << k;
						return 0;
					}
					if (a[i] * a[j] == a[k]) {
						cout << i << " " << j << " " << k;
						return 0;
					}
				}
			}
		}	
	}
	cout << "-1 -1 -1";
	return 0;
}
