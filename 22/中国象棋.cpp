#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <array>
using namespace std;


bool flag=false;
int n, m, x, y, zx, zy;
char maze[1005][1005];
bool vis[1005][1005];
int dir[9][2] {
	{-1, -1},
	{-2, -1},
	{-1, -2},
	{-2, 1},
	{-1, 2},
	{1, -2},
	{2, -1},
	{1, 2},
	{2, 1}
};
bool in(int x, int y) {
	return x >= 1 && x <= n && y >= 1 && y <= m;
}

void dfs(int x, int y) {
//	cout<<"dfs()=";
//	cout<<x<<" "<<y<<endl;
	vis[x][y] = 1;
	for (int i = 1; i <= 8; i++) {
		int tx = x + dir[i][0];
		int ty = y + dir[i][1];
		if (!in(tx, ty) || maze[tx][ty] == '#' || vis[tx][ty] || flag) {
			continue;
		}
		if (maze[tx][ty]=='T'){
			flag = true;
			return;
		}
		dfs(tx, ty);
	}
}
int main() {
	n = 10, m = 9;
//	cin >> x >> y;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin>> maze[i][j] ;
			if(maze[i][j]=='S'){
				x=i;
				y=j;
			}else if(maze[i][j]=='T'){
				zx=i;
				zy=j;
			}
		}
//		getchar();
	}
	dfs(x, y);
	cout << (flag ? "Yes" : "No") << endl;
	return 0;
}
/*
..###.#.#
#...##.##
##.###...
..#.##..#
.#.##....
..#....#.
##.S.#...
#..#...#.
...#..###
#.##..T#.
 */
