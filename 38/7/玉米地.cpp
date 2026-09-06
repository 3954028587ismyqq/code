// 单调队列优化动态规划O(n^2 + q)原O(n^3 + q)
#include <iostream>
using namespace std;
const int N = 300, INF = 0x3fffffff;


int n, len, t, res = INF;
int w[N][N], q[N], ans[N];
int row_nin[N][N], row_nax[N][N];
int col_min[N], col_max[N];
int f[N][N];
void get_min(int* a, int* b, int top) {
	int hh = 0, tt = -1;
	for (int i = 1; i <= top; i++) {
		if (hh <= tt && q[hh] <= i - len) hh++; 
		while (hh <= tt && a[q[tt]] >= a[i]) tt--; 
		q[++tt] = i; 
		b[i] = a[q[hh]]; 
	}
}
void get_max(int* a, int* b, int top) {
	int hh = 0, tt = -1;
	for (int i = 1; i <= top; i++) {
		if (hh <= tt && q[hh] <= i - len) hh++; 
		while (hh <= tt && a[q[tt]] <= a[i]) tt--; 
		q[++tt] = i; 
		b[i] = a[q[hh]]; 
	}
}
int main() {
	cin >> n >> len >> t; 
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> w[i][j];
		}
	}
	for (int i = 1; i <= n; i++) {
		get_min(w[i], row_nin[i], n); 
		get_max(w[i], row_nax[i], n); 
	}
	for (int j = len; j <= n; j++) { 
		for (int i = 1; i <= n; i++) ans[i] = row_nin[i][j]; 
		get_min(ans, col_min, n); 
		
		for (int i = 1; i <= n; i++) ans[i] = row_nax[i][j]; 
		get_max(ans, col_max, n); 
		
		for (int i = len; i <= n; i++) { 
			f[i - len + 1][j - len + 1] = col_max[i] - col_min[i];
//			res = min(res, col_max[i] - col_min[i]);
		}
	}
	while (t--) {
		int x, y;
		cin >> x >> y;
		cout << f[x][y] << endl;
	}
//	cout << res << endl; 
	return 0;
}
