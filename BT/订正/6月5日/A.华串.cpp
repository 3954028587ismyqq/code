#include <iostream>
using namespace std;


int n;
int ans;
string s;
int sum[510];
int main() {
	cin >> n >> s;
	s = " " + s;
	for (int i = 1; i <= n; i++) {
		sum[i] = sum[i - 1] + (s[i] == '1');
	}
	ans = n;
	for (int i = 1; i < n; i++) {
		for (int j = i + 1; j < n; j++) {
			for (int k = j + 1; k < n; k++) {
				int a, b, c, d, aa, bb, cc, dd;
				a = sum[i] - sum[0];
				aa = (i - 0) - a;
				b = sum[j] - sum[i];
				bb = (j - i) - b;
				c = sum[k] - sum[j];
				cc = (k - j) - c;
				d = sum[n] - sum[k];
				dd = (n - k) - d;
				ans = min(ans, a + bb + c + dd);
				ans = min(ans, aa + b + cc + d);
			}
		}
	}
	cout << ans << endl;
	return 0;
}
