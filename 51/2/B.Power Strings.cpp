#include <iostream>
#include <cstring>
using namespace std;


int m, j;
char p[1000010];
int fail[1000010];
int main() {
	while (cin >> p) {
		if (p[0] == '.') break;
		m = strlen(p);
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
		if (m % (m - fail[m - 1] - 1) == 0) cout << m / (m - fail[m - 1] - 1) << endl;
		else cout << 1 << endl;
	}
	return 0;
}
