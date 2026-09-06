#include <iostream>
using namespace std;


bool vis[100][100][100];
int f[100][100][100];
int w(int a, int b, int c) {
	if (vis[a][b][c]) {
		return f[a][b][c];
	}
	vis[a][b][c] = true;
	if (a <= 0 || b <= 0 || c <= 0) {
		f[a][b][c] = 1;
	} else if (a > 20 || b > 20 || c > 20) {
		f[a][b][c] = w(20, 20, 20);
	} else if (a < b && b < c) {
		f[a][b][c] = w(a, b, c - 1) + w(a, b - 1, c - 1) - w(a, b - 1, c);
	} else {
		f[a][b][c] = w(a - 1, b, c) + w(a - 1, b - 1, c) + w(a - 1, b, c - 1) - w(a - 1, b - 1, c - 1);
	}
	return f[a][b][c];
}
int main() {
	int a, b, c;
	cin >> a >> b >> c;
	cout << w(a, b, c) << endl;
	return 0;
}
