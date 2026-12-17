#include <iostream>
using namespace std;


int x, y;
int n, m, cnt;
char a[110][110];
int dx[]{0x0, 0, -1, -1, -1};
int dy[]{0x0, -1, -1, 0, 1};
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> a[i][j];
			if (a[i][j] == 'W') {
				for (int k = 1; k <= 4; k++) {
					x = i + dx[k];
					y = j + dy[k];
					if (a[x][y] == 'W') {
						cnt--;
						break;
					}
				}
				cnt++;
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
