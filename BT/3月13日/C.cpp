#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int n, dp1nn;
int dp1[55][55];
int dp2[55][55];
bool dpf[55][55];
int maze[55][55];
int main() {
	memset(dp1, -1, sizeof(dp1));
	memset(dp2, -1, sizeof(dp2));
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> maze[i][j];
		}
	}
	dp1[0][1] = dp1[1][0] = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (maze[i][j] == -1 || (maze[i - 1][j] == -1 && maze[i][j - 1] == -1)) {
				maze[i][j] = -1;
				continue;
			}
			if (dp1[i - 1][j] > dp1[i][j - 1]) {
				dp1[i][j] = dp1[i - 1][j];
				dpf[i][j] = 1;
			} else {
				dp1[i][j] = dp1[i][j - 1];
				dpf[i][j] = 0;
			}
			dp1[i][j] += maze[i][j];
		}
	}
//	printf("dp1:\n");
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			printf("%d ", dp1[i][j]);
//		}
//		printf("\n");
//	}
//	printf("\n");
	if (dp1[n][n] == -1) {
		cout << 0 <<endl;
		return 0;
	}
	int x, y;
	x = y = n;
	dp1nn = dp1[n][n];
	while (x != 0 && y != 0) {
		maze[x][y] = 0;
		if (dpf[x][y]) x--;
		else y--;
	}
//	printf("maze:\n");
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			printf("%d ", maze[i][j]);
//		}
//		printf("\n");
//	}
//	printf("\n");
	dp2[n][n + 1] = dp2[n + 1][n] = 0;
	for (int i = n; i >= 1; i--) {
		for (int j = n; j >= 1; j--) {
			dp2[i][j] = max(dp2[i + 1][j], dp2[i][j + 1]);
			if (maze[i][j] == 1) {
				dp2[i][j]++;
			}
		}
	}
//	printf("dp2:\n");
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			printf("%d ", dp2[i][j]);
//		}
//		printf("\n");
//	}
//	printf("\n");
	if (dp2[1][1] == -1) {
		cout << 0 << endl;
		return 0;
	}
	cout << dp1nn + dp2[1][1] << endl;
	return 0;
}
