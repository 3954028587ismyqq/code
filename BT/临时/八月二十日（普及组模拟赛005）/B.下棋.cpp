#include <unordered_map>
#include <iostream>
using namespace std;



int n, m;
char a[2010][2010]; // µØÍ¼
bool vis[2010][2010];
int main() {
	for (int i = 0; i <= n; i++) {
		for (int j = 0; j <= m; j++) {
			a[i][j] = 'z';
		}
	}
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		scanf("%s", a[i] + 1);
	}
	cout << a[1][1];
	vis[1][1] = 1;
	for (int k = 2; k <= n + m - 1; k++) {
		char ch = 126;
		for (int x = 1; x <= n; x++) {
			int y = k + 1 - x;
			if (y < 1 || y > m) continue;
			if (vis[x - 1][y] && a[x][y] < ch) ch = a[x][y];
			if (vis[x][y - 1] && a[x][y] < ch) ch = a[x][y];
		}
		cout << ch;
		for (int x = 1; x <= n; x++) {
			int y = k + 1 - x;
			if (y < 1 || y > m) continue;
			if (vis[x - 1][y] && a[x][y] == ch) vis[x][y] = 1;
			if (vis[x][y - 1] && a[x][y] == ch) vis[x][y] = 1;
		}
	}
	cout << endl;
	return 0;
}
