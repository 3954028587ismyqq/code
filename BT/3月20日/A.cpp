#include <iostream>
using namespace std;


int k, n;
int a[25][25];
int c[25][25];
int main() {
	cin >> k >> n;
	for (int i = 1; i <= k; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> a[i][j];
			c[i][a[i][j]] = j;
		}
	}
	
	int ans = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			int cnt = 0;
			for (int x = 1; x <= k; x++) {
				if (c[x][i] < c[x][j]) {
					cnt++;
				}
			}
			if (cnt == k) ans++;
		}
	}
	
	cout << ans << endl;
	return 0;
}
/*
2 20
11 16 4 17 12 18 6 3 19 14 1 8 13 9 2 20 5 15 10 7
4 20 18 17 14 11 19 3 10 16 6 8 13 9 2 12 5 7 1 15
*/
