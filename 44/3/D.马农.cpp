#include <unordered_set>
#include <unordered_map>
#include <iostream>
using namespace std;


int n, cnt;
int a[52][52];
int s[52][52];
unordered_map<int, int> mp;
int sum(int x1, int y1, int x2, int y2) {
	return s[x1][y1] - s[x2 - 1][y1] - s[x1][y2 - 1] + s[x2 - 1][y2 - 1];
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> a[i][j];
			s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + a[i][j];
		}
	}
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++) {
//			printf("\033[31m%d \033[0m", s[i][j]);
//		}
//		printf("\n");
//	}
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			for (int k = 1; k <= i; k++) {
				for (int x = 1; x <= j; x++) {
					mp[sum(i, j, k, x)]++;
				}
			}
			for (int k = i + 1; k <= n; k++){
				for (int x = j + 1; x <= n; x++) {
					int t = sum(k, x, i + 1, j + 1);
					cnt += mp[t];
//					if (mp[t] != 0) {
//						printf("\033[32m(%d, %d) -> (%d, %d) ==>> %d\033[0m\n", k, x, i + 1, j + 1, mp[t]);
//					}
				}
			}
			mp.clear();
			for (int k = 1; k <= i; k++) {
				for (int x = j; x <= n; x++) {
					mp[sum(i, x, k, j)]++;
				}
			}
			for (int k = i + 1; k <= n; k++){
				for (int x = 1; x <= j - 1; x++) {
					int t = sum(k, j - 1, i + 1, x);
					cnt += mp[t];
				}
			}
			mp.clear();
		}
	}
	cout << cnt << endl;
	return 0;
}
/*
3
1 2 3
4 5 6
7 8 9
*/
