#include <iostream>
#include <cstring>
using namespace std;


int n, m, j;
char t[1010];
char p[1010];
int fail[1010];
int main() {
	while (cin >> t) {
		if (t[0] == '#') break;
		cin >> p;
		n = strlen(t);
		m = strlen(p);
		// build fail
		fail[0] = -1;
		for (int i = 1; i < m; i++) {
			j = fail[i - 1];
			while (j >= 0 && p[j + 1] != p[i]) {
				j = fail[j];
			}
			if (p[j + 1] == p[i]) {
				j++;
			}
			fail[i] = j;
		}
		// KMP
		j = -1;
		int ans = 0;
		for (int i = 0; i < n; i++) {
			while (j >= 0 && p[j + 1] != t[i]) {
				j = fail[j];
			}
			if (p[j + 1] == t[i]) {
				j++;
				if (j + 1 == m) {
					ans++;
					j = -1;
				}
			}
		}
		cout << ans << endl;
	}
	return 0;
}
