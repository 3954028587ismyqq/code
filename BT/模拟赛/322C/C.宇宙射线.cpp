#include <iostream>
using namespace std;


int n, t = 0;
int a[2000010];
int b[2000010];
int c[2000010];
long long ans = 0;
bool check() {
	for (int i = n; i >= 2; i--) {
		if (b[i] == i) continue;
		else if (b[i - 1] == i) b[i - 1] = b[i];
		else return 1;
	}
	return 0;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		b[n - i + 1] = a[i];
	}
	for (int i = n; i >= 1; i--) {
		if (a[i] > c[t]) 
			c[++t] = a[i];
	}
	for (int i = 1; i <= n - 1; i++) {
		ans += t - 1;
		if (t > 1 && c[t - 1] == c[t] - 1) t--;
		else c[t]--, ans++;
	}
	if (check()) ans++;
	cout << ans << endl;
	return 0;
}
