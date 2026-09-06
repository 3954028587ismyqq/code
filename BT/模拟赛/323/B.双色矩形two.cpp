#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;


int xc, yc;
int t, n, k;
int x[55], y[55];
int nx[55], ny[55];
pair<int, int> a[55];
int64_t sum1[55][55];
int64_t sum0[55][55];
unordered_map<int, int> idx;
unordered_map<int, int> idy;
int main() {
	cin >> t;
	while (t--) {
		xc = yc = 0;
		idx.clear();
		idy.clear();
		memset(sum1, 0, sizeof(sum1));
		memset(sum0, 0, sizeof(sum0));
		cin >> n >> k;
		for (int i = 1; i <= k; i++) {
			cin >> x[i] >> y[i];
			a[i] = {x[i], y[i]};
			if (a[i] == a[i - 1]) {
				k -= 2;
				i -= 2;
			}
		}
		sort(x + 1, x + k + 1);
		sort(y + 1, y + k + 1);
		for (int i = 1; i <= k; i++) {
			if (x[i] != x[i - 1]) {
				nx[++xc] = x[i];
				idx[x[i]] = xc;
			}
			if (y[i] != y[i - 1]) {
				ny[++yc] = y[i];
				idy[y[i]] = yc;
			}
		}
		nx[xc + 1] = ny[yc + 1] = n;
		//
//		for (int i = 1; i <= xc; i++) {
//			printf("\ni:%d\n", i);
//			printf("nx[%d] = %d\n", i, nx[i]);
//			printf("ny[%d] = %d\n", i, ny[i]);
//			printf("idx[%d] = %d\n", x[i], idx[x[i]]);
//			printf("idy[%d] = %d\n", y[i], idy[y[i]]);
//		}
		//
		for (int i = 1; i <= k; i++) {
			auto[x, y] = a[i];
			if ((x + y) % 2 == 0) sum1[idx[x]][idy[y]]++;
			if ((x + y) % 2 == 1) sum0[idx[x]][idy[y]]++;
		}
		for (int i = 1; i <= xc; i++) {
			for (int j = 1; j <= yc; j++) {
				sum1[i][j] += sum1[i - 1][j] + sum1[i][j - 1] - sum1[i - 1][j - 1];
				sum0[i][j] += sum0[i - 1][j] + sum0[i][j - 1] - sum0[i - 1][j - 1];
			}
		}
		//
//		printf("\nsum1: \n");
//		for (int i = 1; i <= xc; i++) {
//			for (int j = 1; j <= yc; j++) {
//				printf("%lld ", sum1[i][j]);
//			}
//			printf("\n");
//		}
//		printf("sum0: \n");
//		for (int i = 1; i <= xc; i++) {
//			for (int j = 1; j <= yc; j++) {
//				printf("%lld ", sum0[i][j]);
//			}
//			printf("\n");
//		}
		//
		int64_t ans = 1, ret = 0;
		for (int sx = 1; sx <= xc; sx++) {
			for (int ex = sx; ex <= xc; ex++) {
				for (int sy = 1; sy <= yc; sy++) {
					for (int ey = sy; ey <= yc; ey++) {
						int64_t ct0 = (sum0[ex][ey] - sum0[sx - 1][ey] - sum0[ex][sy - 1] + sum0[sx - 1][sy - 1]) * 2;
						int64_t ct1 = (sum1[ex][ey] - sum1[sx - 1][ey] - sum1[ex][sy - 1] + sum1[sx - 1][sy - 1]) * 2;
//						printf("\nct0: %lld\nct1: %lld\n\n", ct0, ct1);
						if ((nx[ex] - nx[sx] + 1) * (ny[ey] - ny[sy] + 1) % 2 == 1) {
							if ((nx[sx] + ny[sy]) % 2 == 1) ct0++;
							if ((nx[sx] + ny[sy]) % 2 == 0) ct1++;
						}
						ret = abs(ct0 - ct1);
//						printf("ct0: %lld\nct1: %lld\nret: %lld\n", ct0, ct1, ret);
//						printf("nx[sx]: %d\nny[sy]: %d\n", nx[sx], ny[sy]);
						if ((nx[ex] - nx[sx] + 1) * (ny[ey] - ny[sy] + 1) % 2 == 1) {
//							printf("It is ji square!\n");
							if ((ct0 > ct1 && (nx[sx] + ny[sy]) % 2 == 0) || (ct1 > ct0 && (nx[sx] + ny[sy]) % 2 == 1)) {
//								printf("It is hopeful!\n");
								bool f = 0;
								if (nx[sx] - nx[sx - 1] > 1) f = 1;
								if (ny[sy] - ny[sy - 1] > 1) f = 1;
								if (nx[ex + 1] - nx[ex] > 1) f = 1;
								if (ny[ey + 1] - ny[ey] > 1) f = 1;
								ret += f;
//								if (f) printf("It is addful!\n");
							}
						} else {
							if ((ct0 > ct1 && (nx[sx] + ny[sy]) % 2 == 1) || (ct1 > ct0 && (nx[sx] + ny[sy]) % 2 == 0)) {
								bool f = 0;
								if (nx[sx] - nx[sx - 1] > 1 && ny[sy] - ny[sy - 1] > 1) f = 1;
								if (nx[ex + 1] - nx[ex] > 1 && ny[ey + 1] - ny[ey] > 1) f = 1;
								ret += f;
//								if (f) printf("It is addful!\n");
							}
							if ((ct0 > ct1 && (nx[sx] + ny[sy]) % 2 == 0) || (ct1 > ct0 && (nx[sx] + ny[sy]) % 2 == 1)) {
								bool f = 0;
								if (nx[sx] - nx[sx - 1] > 1 && ny[ey + 1] - ny[ey] > 1) f = 1;
								if (ny[sy] - ny[sy - 1] > 1 && nx[ex + 1] - nx[ex] > 1) f = 1;
								ret += f;
//								if (f) printf("It is addful!\n");
							}
						}
						ans = max(ans, ret);
					}
				}
			}
		}
		cout << ans << endl;
	}
	return 0;
}
/*

*/
