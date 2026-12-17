#include <iostream>
using namespace std;


int n, m;
char maze[1005][1005];
void dfs(int x, int y) {
	maze[x][y] = '0';
	int tx, ty;
	for (tx = 1, ty = y; tx <= n; tx++) {
		if(maze[tx][ty]=='1'){
			dfs(tx,ty);
		}
	}
	for (tx = x, ty = 1; ty <= m; ty++) {
		if(maze[tx][ty]=='1'){
			dfs(tx,ty);
		}
	}
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> maze[i][j];
		}
	}
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (maze[i][j] == '1') {
				ans++;
				dfs(i, j);
			}
		}
	}
	cout << ans << endl;
	return 0;
}
/*
 */
