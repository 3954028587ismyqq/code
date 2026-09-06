#include<iostream>
#include<algorithm>
using namespace std;


int n, v;
int m[5005], w[5005], s[5005], f[50005];
int main() {
	cin >> n >> v;
	for (int i = 1; i <= n; i++) {
		cin >> m[i] >> w[i] >> s[i];
	}
	for (int i = 1; i <= n; i++) {
		if (m[i] * w[i] >= v) {
			for (int j = w[i]; j <= v; j++) {
				f[j] = max(f[j], f[j - w[i]] + s[i]);
			}
		} else {
			int l = 1, r = m[i];
			while (l < r) {
				for (int j = v; j >= l * w[i]; j--) {
					f[j] = max(f[j], f[j - w[i] * l] + l * s[i]);
				}
				r -= l;
				l += l;
			}
			for (int j = v; j >= r * w[i]; j--) {
				f[j] = max(f[j], f[j - r * w[i]] + r * s[i]);
			}
		}
	}
	cout << f[v];
}


