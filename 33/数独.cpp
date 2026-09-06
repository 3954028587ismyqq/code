#include <iostream>
#define get_value(x, y) val[x][y]
#define get_check(x, y) (y - 1) / 3 * 3 + (x - 1) / 3
#define cheak(x, y, v) !row[x][v] && !column[y][v] && !check[get_check(x, y)][v]
using namespace std;


char c;
int a[20][20], ans = 0;
bool row[20][20];
bool column[20][20];
bool check[20][20];
int val[20][20] {
	{0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
	{0, 6, 6, 6, 6, 6, 6, 6, 6, 6},
	{0, 6, 7, 7, 7, 7, 7, 7, 7, 6},
	{0, 6, 7, 8, 8, 8, 8, 8, 7, 6},
	{0, 6, 7, 8, 9, 9, 9, 8, 7, 6},
	{0, 6, 7, 8, 9, 10, 9, 8, 7, 6},
	{0, 6, 7, 8, 9, 9, 9, 8, 7, 6},
	{0, 6, 7, 8, 8, 8, 8, 8, 7, 6},
	{0, 6, 7, 7, 7, 7, 7, 7, 7, 6},
	{0, 6, 6, 6, 6, 6, 6, 6, 6, 6}
};
inline void dfs(int x, int y, int sum) {
	if (y > 9) {
		y = 1;
		x++;
	}
	if (x > 9) { // 得出解
		ans = max(ans, sum);
		return;
	}
	if (a[x][y]) {
		dfs(x, y + 1, sum + get_value(x, y) * a[x][y]);
		return;
	}
	for (int i = 1; i <= 9; i++) { // 枚举值
		if (cheak(x, y, i)) {
			a[x][y] = i;
			row[x][i] = column[y][i] = check[get_check(x, y)][i] = true; 
			dfs(x, y + 1, sum + get_value(x, y) * i);
			a[x][y] = 0;
			row[x][i] = column[y][i] = check[get_check(x, y)][i] = false; 
		}
	}
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	for (int i = 1; i <= 9; i++) {
		for (int j = 1; j <= 9; j++) {
			cin >> c;
			if (c != '*') {
				int x = c - '0';
				a[i][j] = x;
				row[i][x] = column[j][x] = check[get_check(i, j)][x] = true;
			} else {
				a[i][j] = 0;
				a[i][0]++;
			}
		}
	}
	for (int i = 1; i <= 9; i++) {
		for (int j = i + 1; j <= 9; j++) {
			if (a[i][0] > a[j][0]) {
				swap(a[i], a[j]);
				swap(val[i], val[j]);
			}
		}
	}
	dfs(1, 1, 0);
	cout << (ans == 0 ? -1 : ans) << endl;
	return 0;
}
/*
0 0 0 0 0 6 0 0 3
0 0 0 0 0 0 6 0 0
0 0 0 0 0 3 0 0 0
0 0 0 1 0 0 2 0 0
0 0 0 0 3 0 0 0 4
0 2 7 0 0 0 0 3 0
1 0 0 0 6 8 4 7 9
0 9 6 2 7 0 1 0 5
8 0 0 0 9 0 3 0 0
*/
