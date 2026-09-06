#include <iostream>
using namespace std;


int n;
int x, y;
int a[55][55];
int main() {
	cin >> n;
	a[0][n + 1] = 1;
	x = (n + 1) / 2;
	y = 1;
	for (int i = 1; i <= n * n; i++, x++, y--) {
//		printf("(%d, %d):%d", y, x, a[y][x]);
		if (a[y][x]) x--, y += 2;
		if (y <= 0) y = n;
		if (x > n) x = 1;
		a[y][x] = i;
//		printf(" --- (%d, %d):%d\n", y, x, a[y][x]);
	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cout << a[i][j] << " ";
		}
		cout << endl;
	}
	return 0;
}
/*
0 0 0 -1 
8 1 6 0
3 5 7 0
4 9 2 0

*/
