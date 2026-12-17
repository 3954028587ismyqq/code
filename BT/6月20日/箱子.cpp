#include <iostream>
#include <cstring>
using namespace std;


int t, n, ans;
int l, r, maxl, maxr;
char a[1000010];
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
		}
		l = r = 1;
		maxl = maxr = 1;
		//printf("l:%d\tr:%d\t\tmaxl:%d\tmaxr:%d\n", l, r, maxl, maxr);
		for (int i = 1; i <= n; i++) {
			if (a[i] == '_') {
				l = i + 1;
				//printf("update l\n");
			} else {
				r = i;
				//printf("update r\n");
			}
			if (maxr - maxl <= r - l) { //!!! ERCO:无法处理相同的方案中寻找最优解
				maxl = l;
				maxr = r;
				//printf("update maxl/maxr\n");
			}
			//printf("l:%d\tr:%d\t\tmaxl:%d\tmaxr:%d\n", l, r, maxl, maxr);
		}
		l = maxl;
		r = maxr;
//		for (int i = 1; i <= n; i++) {
//			cout << (i == l || i == r ? '^' : a[i]);
//		}
//		cout << endl << endl;
		ans = 0;
		for (int i = 1; i <= n; i++) {
			if (i < l) {
				ans += l - i;
				l--;
			}
			if (r < i) {
				ans += i - r;
				r++;
			}
		}
		cout << ans << endl;
	}
	return 0;
}
/*
1 3
_@_
*/
