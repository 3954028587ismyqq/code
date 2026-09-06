#include <iostream>
#include <cmath>
using namespace std;


int n, m;
int a[100010];
int st[100010][20];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		st[i][0] = a[i];
	}
	for (int j = 1; (1 << j) <= n; j++) {
		for (int i = 1; i + (1 << j) - 1 <= n; i++) {
			st[i][j] = min(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
		}
	}
//	for (int j = 0; (1 << j) <= n; j++) {
//		for (int i = 1; i + (1 << j) - 1 <= n; i++) {
//			printf("%d\t", st[i][j]);
//		}
//		cout << endl;
//	}
//	cout << endl;
	while(m--) {
		int l, r;
		cin >> l >> r;
		int k = log2(r - l + 1);
		cout << min(st[l][k], st[r - (1 << k) + 1][k]) << " ";
//		cout << endl;
	}
	return 0;
}
/*
9 9
12 7 20 10 9 19 16 6 3 
3 6
2 4
7 9
9 9
8 8
9 9
2 8
2 7
5 6
*/
