#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <array>
using namespace std;


int n, m, ans=0;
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
int dfs(int x, int y, int cnt) {
	int ans = 1;
	for (int i = 1; i <= 4; i++) {
		int tx = x + dir[i][0];
		int ty = y + dir[i][1];
		if (!in(tx, ty) || maze[tx][ty] >= maze[x][y]) {
			continue;
		}
		ans = max(dfs(tx, ty, cnt+1)+1, ans);
	}
	return ans;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> maze[i][j];
		}
	}
	int mx=0,my=0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (mx+my == 0){
				
			}
//			ans = max(dfs(i, j, 0), ans);
		}
	}
	cout << ans << endl;
	return 0;
}
/*
*/
