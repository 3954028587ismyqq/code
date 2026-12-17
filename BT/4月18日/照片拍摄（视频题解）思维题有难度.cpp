#include <iostream>
using namespace std;


int a[180001], b[100801], c[100801], d[100801];
int main() {
	int n;
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		cin >> b[i];
		c[b[i]] = i;
	}
	for (int i = 1; i <= n; i++) {
		d[i] = c[a[i]];
	}
	int cnt = 0, x = 0;
	for (int i = 1; i <= n; i++) {
		if (x <= d[i]) {
			x = d[i];
		} else {
			cnt++;
		}
	}
	cout << cnt << endl;
	return 0;
}
