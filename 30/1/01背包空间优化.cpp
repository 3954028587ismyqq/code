#include <iostream>
#include <cstring>
using namespace std;


int n, v;
int f[1010];
int w[21], c[21];
int main() {
	cin >> n >> v;
	for (int i = 1; i <= n; i++) {
		cin >> w[i] >> c[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = v; j >= c[i]; --j) {
			f[j] = max(f[j - c[i]] + w[i], f[j]);
		}
	}
	cout << f[v] << endl;
	return 0;
}
