#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;

const int inf = 0x3fffffff;


int A, B, C, D;
double f[15][15][15][15][5][5];
double dfs(int a, int b, int c, int d, int x, int y) {
	double& v = f[a][b][c][d][x][y];
	if (v >= 0) return v;
	int as = a + (x == 0) + (y == 0);
	int bs = b + (x == 1) + (y == 1);
	int cs = c + (x == 2) + (y == 2);
	int ds = d + (x == 3) + (y == 3);
	if (as >= A && bs >= B && cs >= C && ds >= D) return v = 0;
	int sum = a + b + c + d + (x != 4) + (y != 4);
	sum = 54 - sum;
	if (sum <= 0) return v = inf;
	v = 1;
	if (a < 13) v += (13.0 - a) / sum * dfs(a + 1, b, c, d, x, y);
	if (b < 13) v += (13.0 - b) / sum * dfs(a, b + 1, c, d, x, y);
	if (c < 13) v += (13.0 - c) / sum * dfs(a, b, c + 1, d, x, y);
	if (d < 13) v += (13.0 - d) / sum * dfs(a, b, c, d + 1, x, y);
	if (x == 4) {
		v += min({
			1.0 / sum * dfs(a, b, c, d, 0, y),
			1.0 / sum * dfs(a, b, c, d, 1, y),
			1.0 / sum * dfs(a, b, c, d, 2, y),
			1.0 / sum * dfs(a, b, c, d, 3, y)
		});
	}
	if (y == 4) {
		v += min({
			1.0 / sum * dfs(a, b, c, d, x, 0),
			1.0 / sum * dfs(a, b, c, d, x, 1),
			1.0 / sum * dfs(a, b, c, d, x, 2),
			1.0 / sum * dfs(a, b, c, d, x, 3)
		});
	}
	return v;
}
int main() {
	memset(f, -1, sizeof(f));
	cin >> A >> B >> C >> D;
	printf("%.3f\n", (dfs(0, 0, 0, 0, 4, 4) >= inf / 2 ? -1.000 : dfs(0, 0, 0, 0, 4, 4)));
	return 0;
}
