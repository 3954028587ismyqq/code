#include <iostream>
using namespace std;


int ans = 0, n;
bool ok[25][25], yes[25][25];
bool lie[2][15], dj1[2][25], dj2[2][25];
void dfs(int i = 1) {
	if (i > n) {
		ans++;
		return;
	}
	for (int j = 1; j <= n; j++) {
		if (ok[i][j] && !yes[i][j]) {
			if (!lie[0][j] && !dj1[0][i + j] && !dj2[0][i - j + n]) {
				lie[0][j] = dj1[0][j + i] = dj2[0][i - j + n] = yes[i][j] = true;
				for (int k = 1; k <= n; k++) {
					if (ok[i][k] && !yes[i][k]) {
						if (!lie[1][k] && !dj1[1][i + k] && !dj2[1][i - k + n]) {
							lie[1][k] = dj1[1][k + i] = dj2[1][i - k + n] = yes[i][k] = true;
							dfs(i + 1);
							lie[1][k] = dj1[1][k + i] = dj2[1][i - k + n] = yes[i][k] = false;
						}
					}
				}
				lie[0][j] = dj1[0][j + i] = dj2[0][i - j + n] = yes[i][j] = false;
			}
		}
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> ok[i][j];
		}
	}
	dfs();
	cout << ans << endl;
	return 0;
}
