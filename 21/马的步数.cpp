#include <cstdio>
#include <iostream>
#include <algorithm>
#include <string>
#include <array>
using namespace std;
int n, m, x, y;
string maze[1005];
bool vis[1005][1005][4];
/*
.#.#.
#...#
..S..
#...#
.#.#.
 */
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
	return x >= 1 && x <= n && y >= 0 && y <= m - 1;
}

void dfs(int x, int y, int cnt) {
	//  cout<<"dfs()=";
	//  cout<<x<<" "<<y<<endl;
	//  if (cnt == 3) {
	//    maze[x][y] = '3';
	//  } else if (cnt == 2) {
	//    maze[x][y] = '2';
	//  } else {
	//    maze[x][y] = '1';
	//  }
	maze[x][y] = '#';
	vis[x][y][cnt] = 1;
	cnt++;
	for (int i = 1; i <= 8; i++) {
		//      cout<<endl;
		//      cout<<"i="<<i<<" ";
		int tx = x + dir[i][0];
		int ty = y + dir[i][1];
		if (cnt > 3 || !in(tx, ty) || vis[tx][ty][cnt]) {
			continue;
		}
		dfs(tx, ty, cnt);
	}
}
int main() {
	cin >> n >> m;
	cin >> x >> y;
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= m-1; j++) {
			maze[i] += '.';
		}
	}
	//  for (int i = 1; i <= n; i++) {
	//      for (int j = 1; j <= m; j++) {
	//          cout << maze[i][j];
	//      }
	//      cout << endl;
	//  }
	//  return 0;
	//  cout << "###################" << endl;
	dfs(x, y, 0);
	for (int i = 1; i <= n; i++) {
		cout << maze[i] << endl;
	}
	return 0;
}
/*
25 25
10 10

5 5
3 3

13 13
6 6
 */
