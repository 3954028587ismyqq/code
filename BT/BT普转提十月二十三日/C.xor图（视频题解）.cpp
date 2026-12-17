#include <iostream>
using namespace std;


int n;
double f[2];
int a[1000010];
char op[1000010];
double p[2000010];
int main() {
	cin >> n;
	for (int i = 0; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= n; i++) cin >> op[i];
	for (int i = 1; i <= n; i++) cin >> p[i];
	double ans = 0;
	for (int k = 20; k >= 0; k--) {
		f[0] = f[1] = 0;
		f[(a[0] >> k) & 1] = 1;
		for (int i = 1; i <= n; i++) {
			double t[2] = {f[0], f[1]};
			int b = (a[i] >> k) & 1;
			if (op[i] == '^') {
				f[0] = p[i] * t[0] + (1 - p[i]) * t[b];
				f[1] = p[i] * t[1] + (1 - p[i]) * t[!b];
			} else if (op[i] == '&') {
				if (b) {
					f[0] = t[0];
					f[1] = t[1];
				} else {
					f[0] = p[i] * t[0] + (1 - p[i]) * 1.0;
					f[1] = p[i] * t[1];
				}
			} else {
				if (b) {
					f[0] = p[i] * t[0];
					f[1] = p[i] * t[1] + (1 - p[i]) * 1.0;
				} else {
					f[0] = t[0];
					f[1] = t[1];
				}
			}
		}
		ans += f[1] * (1 << k);
	}
	printf("%.6f", ans);
	return 0;
}
