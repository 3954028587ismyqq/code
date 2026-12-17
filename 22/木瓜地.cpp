#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <array>
using namespace std;


int n, m;
int cnt = 0;
int maze[1005][1005];
int dir[5][2] {
	{-1, -1},
	{0, -1},
	{0, 1},
	{-1, 0},
	{1, 0}
};
bool in(int x, int y) {
	return x >= 1 && x <= n && y >= 1 && y <= m;
}
void dfs(int x, int y) {
	cnt += maze[x][y];
	maze[x][y] = -1;
//	cout << endl;
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= m; j++) {
//			if (i == x && j == y){
//				cout << '@' << " ";
//			}else{
//				cout << maze[i][j] << " ";
//			}
//		}
//		cout << endl;
//	}
	if (x == n && y == m){
		return ;
	}
	int mx = 0, my = 0;
	for (int i = 1; i <= 4; i++) {
		int tx = x + dir[i][0];
		int ty = y + dir[i][1];
//		cout << "\t\t\t\t\t\t   " << tx << "," << ty << endl;
		if (!in(tx, ty)) {
			continue;
		}
//		cout << "\t\tbj mxy txy " << maze[mx][my] << " " << maze[tx][ty] << endl; 
//		cout << "\t\t\t   " << mx << "," << my << " " << tx << "," << ty << endl;
		if (maze[mx][my] < maze[tx][ty]) {
//			cout << "\t\t\tswap mxy txy " << maze[mx][my] << " " << maze[tx][ty] << endl; 
//			cout << "\t\t\t\t     " << mx << "," << my << " " << tx << "," << ty << endl;
			mx = tx;
			my = ty;
		}
	}
	dfs(mx, my);
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> maze[i][j];
		}
	}
	dfs(1, 1);
	cout << cnt << endl;
	return 0;
}
/*
5 6
100	109	137	47	103	97
88  46  29  35  91  7
79  67  30  75  18  23
70  149 73  107 141 125
69  21  101 61  26  145


5 6
>	>	>	>	>	|
			|	<	<
			|
			>	>	|
			       	$

5 6
100	109	137	47	103	97
			35  91  7
			75
			107 141 125
					145


*/
