#include <iostream>
using namespace std;


string s;
int n, m, x, y;
int bx, by, sum;
char maze[25][25];
void run(int dx, int dy) { // O(n)
	while (maze[x][y] != '*' && maze[x][y] != '#') x += dx, y += dy;
	bx = x, by = y;
	x -= dx, y -= dy;
	sum += (maze[x][y] - '0');
	maze[x][y] = '0';
}
int main() { // O(nm)
	cin >> n;
	for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) cin >> maze[i][j]; // O(n ^ 2) = O(400)
	cin >> x >> y >> m >> s;
	sum = 0;
	for (char op : s) { // O(mn)
		switch (op) {
			case 'U':run(-1, 0);break;
			case 'D':run(1, 0);break;
			case 'L':run(0, -1);break;
			case 'R':run(0, 1);break;
			case 'B': maze[bx][by] = '0';break;
		}
	}
	cout << sum << endl;
	return 0;
}
