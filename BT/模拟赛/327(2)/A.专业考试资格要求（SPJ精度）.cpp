#include <iostream>
using namespace std;


int n, k;
double ans;
double cnt, oc;
char _a[1000010];
char* a = _a - 1;
int ho[1000010];
int hx[1000010];
int main() {
	ans = cnt = oc = 0;
	cin >> n >> k >> _a;
	for (int i = n; i >= 1; i--) {
		if (a[i] == 'x') hx[i] = hx[i + 1] + 1;
		if (a[i] == 'o') ho[i] = ho[i + 1] + 1;
	}
	for (int i = 0; i <= n + 1; i++) cout << hx[i] << " ";
	cout << endl;
	for (int i = 0; i <= n + 1; i++) cout << ho[i] << " ";
	cout << endl;
	for (int r = 1, l = 1; r <= n; r++, cnt++) {
		if (a[r] == 'o') oc++;
		if (l + hx[l] <= r && a[l] == 'x') {
			cnt -= hx[l];
			l += hx[l];
		}
		while (l + ho[l] + hx[l + ho[l]] <= r && a[l] == 'o' && (oc - ho[l]) >= k && (cnt - ho[l] - hx[l + ho[l]]) && \
			   (oc - ho[l]) / (cnt - ho[l] - hx[l + ho[l]]) >= oc / cnt) {
			oc -= ho[l];
			cnt -= ho[l] + hx[l + ho[l]];
			l += ho[l] + hx[l + ho[l]];
		}
		if (oc && oc >= k) {
			ans = max(ans, oc / cnt);
		}
		printf("r:%d\n\tl:%d\n\toc:%f\n\tcnt:%f\n\tans:%.10f\n", r, l, oc, cnt, ans);
	}
	printf("%.10f", ans);
	return 0;
}
/*
5 1
xxoxx
*/
