#include <iostream>
using namespace std;


int n, m, cnt = 0, maxn = 0;
char maze[1005][1005];
int dp[1005][1005];
int f(int i, int j) {
	return maze[i][j] == '#';
}
void g(int i, int j) {
	if (f(i, j)) {
		dp[i][j]++;
	}
}
int main() {
	cin >> n >> m;
	for (int i = 0; i <= n + 3; i++) {
		for (int j = 0; j <= m + 3; j++) {
			maze[i][j] = '.';
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> maze[i][j];
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			int sum = f(i, j) + f(i - 1, j) + f(i + 1, j) + f(i, j - 1) + f(i, j + 1);
			if (sum == 0) {
				cnt++;
			} else if (sum == 1) {
				g(i, j);
				g(i - 1, j);
				g(i + 1, j);
				g(i, j - 1);
				g(i, j + 1);
			}
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			maxn = max(maxn, dp[i][j]);
		}
	}
//	printf("%d + %d = %d\n", cnt, maxn, cnt + maxn);
	cout << cnt + maxn << endl;
	return 0;
}
