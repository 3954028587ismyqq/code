#include <iostream>
using namespace std;


int n, l, r, mid;
int64_t a[100010];
int64_t b[100010];
int64_t suma[100010];
int64_t sumb[100010];
bool check(const int& k) {
	for (int l = 1; l + k - 1 <= n; l++) {
		int r = l + k - 1;
		if ((suma[r] - suma[l - 1]) >= 0 && \
					(sumb[r] - sumb[l - 1]) >= 0) {
			return true;
		}
	}
	return false;
}
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		scanf("%lld", &a[i]);
		suma[i] = suma[i - 1] + a[i];
//		printf("\033[31m%lld \033[0m", suma[i]);
	}
//	cout << endl;
	for (int i = 1; i <= n; i++) {
		scanf("%lld", &b[i]);
		sumb[i] = sumb[i - 1] + b[i];
//		printf("\033[31m%lld \033[0m", sumb[i]);
	}
//	cout << endl;
	l = 1, r = n;
	while (l < r) {
		mid = (l + r + 1) >> 1;
		if (check(mid)) {
			l = mid;
		} else {
			r = mid - 1;
		}
//		cout << l << " " << mid << " " << r << endl;
	}
	printf("%d", l);
	return 0;
}
