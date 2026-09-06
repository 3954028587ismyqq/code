#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


long long n, m;
vector<long long> state[1 << 12];
long long vis[15][15];
long long st[1 << 12];
long long f[12][1 << 12];
int main() {
	while (cin >> n >> m, n || m) {
		if (vis[n][m]) {
			cout << vis[n][m] << endl;
			continue;
		}
		for (long long i = 0; i < (1 << n); i++) {
			long long cnt = 0;
			bool is = true;
			for (long long j = 0; j < n; j++) {
				if ((i >> j) & 1) {
					if (cnt & 1) {
						is = false;
						break;
					}
					cnt = 0;
				} else {
					cnt++;
				}
			}
			if (cnt & 1) {
				is = false;
			}
			st[i] = is;
		}
		for (long long j = 0; j < (1 << n); j++) {
			state[j].clear();
			for (long long k = 0; k < (1 << n); k++) {
				if ((j & k) == 0 && st[j | k]) {
					state[j].push_back(k);
				}
			}
		}
		memset(f, 0, sizeof(f));
		f[0][0] = 1;
		for (long long i = 1; i <= m; i++) {
			for (long long j = 0; j < (1 << n); j++) {
				for (long long k : state[j]) {
					f[i][j] += f[i - 1][k];
				}
			}
		}
		cout << f[m][0] << endl;
	}
	return 0;
}
