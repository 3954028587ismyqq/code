#include <cstring>
#include <iostream>
#define N 1e5
#define INF 1e9
using namespace std;


int n, b, f[100010], v[100010];
int x, now, ans;
int main() {
	cin >> n >> b;
	for (int i = 0; i <= N; i++) {
		f[i] = INF;
	}
	f[0] = 0;
	
//	cout << endl << "dp:";
//	for (int i = 0; i <= 20; i++) {
//		cout << f[i] << " ";
//	}
//	cout << endl;
	
	for (int i = 1; i <= b; i++) {
		cin >> v[i];
		for (int j = v[i]; j <= N; j++) {
//			if (v[i] == 7 && (j == 7 || j == 12)) {
//				printf("\t\tf[%d]:%d f[%d]:%d + 1\n", j, f[j], j - v[i], f[j - v[i]]);
//			}
			if (f[j - v[i]] + 1 < f[j]) {
//				printf("updata:\n");
//				printf("\tf[%d]:%d > f[%d]:%d + 1\n", j, f[j], j - v[i], f[j - v[i]]);
				f[j] = f[j - v[i]] + 1;
			}
		}
	}
	
//	cout << endl << "dp:";
//	for (int i = 0; i <= 20; i++) {
//		cout << f[i] << " ";
//	}
//	cout << endl;
	
	now = ans = 0;
	for (int i = 1; i <= n; i++) {
		cin >> x;
		x -= now;
		now += x;
		now = max(0, now - 1);
		if (x < 0) {
			cout << "x < 0" << endl;
			cout << -1 << endl;
			return 0;
		}
		if (f[x] == INF) {
			cout << "f[x] == INF" << endl;
			cout << -1 << endl;
			return 0;
		}
		ans += f[x];
	}
	cout << ans << endl;
	return 0;
}
/*
5 2

5 
7 
0

17
16
20
19
*/
