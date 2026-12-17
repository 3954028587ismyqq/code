#include <iostream>
using namespace std;


int n, m;
int a[405];
int i = 2;
int ans = 0;
int main() {
	cin >> a[1] >> a[2];
	cin >> m >> n;
	ans += a[1];
	while (i <= n && a[i] <= m) {
		ans += a[i];
		i++;
		a[i] = a[i - 2] + a[i - 1];
	}
	cout << ans << endl;
}
