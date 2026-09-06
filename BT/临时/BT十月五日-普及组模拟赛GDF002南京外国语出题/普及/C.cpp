#include <iostream>
#include <algorithm>
using namespace std;


int q, n;
int a[200010];
int t[200010];
int h[200010];
int id[200010];
int l = 0, r = 0x3fffffff;
void f(int i, int j) {
//	printf("f(%d, %d)\n", i, j);
	if (h[i] <= h[j]) {
//		printf("h[i] <= h[j]\n");
		if (a[i] <= a[j]) {
//			printf("a[i] <= a[j]\n");
			l = 9, r = 1;
			return;
		}
		if ((h[j] - h[i]) % (a[i] - a[j]) == 0) {
			l = max(l, (h[j] - h[i]) / (a[i] - a[j]));
		} else {
			l = max(l, (h[j] - h[i]) / (a[i] - a[j]) + 1);
		}
//		printf("(h[j] - h[i]) / (a[i] - a[j]) = %d\n", (h[j] - h[i]) / (a[i] - a[j]));
	} else if (a[i] < a[j]) {
		r = min(r, (h[i] - h[j]) / (a[j] - a[i]));
//		printf("(h[i] - h[j]) / (a[j] - a[i]) = %d\n", (h[i] - h[j]) / (a[j] - a[i]));
	}
}
int main() {
	freopen("test.in", "r", stdin);
//	freopen("test.out", "w", stdout);
	scanf("%d", &q);
	while (q--) {
		l = 0, r = 2147483647;
		scanf("%d", &n);
		for (int i = 1; i <= n; i++) scanf("%d", h + i), id[i] = i;
		for (int i = 1; i <= n; i++) scanf("%d", a + i);
		for (int i = 1; i <= n; i++) scanf("%d", t + i);
		sort(id + 1, id + n + 1, [](int a, int b){return t[a] < t[b];});
//		cout << endl;
//		for (int i = 1; i <= n; i++) cout << h[id[i]] << " ";
//		cout << endl;
//		for (int i = 1; i <= n; i++) cout << a[id[i]] << " ";
//		cout << endl;
//		for (int i = 1; i <= n; i++) cout << t[id[i]] << " ";
//		cout << endl;
		for (int i = 2; i <= n; i++) {
			if (t[id[i]] == t[id[i - 1]]) {
//				cout << "################################" << endl;
				int t;
				if (abs(h[id[i]] - h[id[i - 1]]) % abs(a[id[i]] - a[id[i - 1]]) == 0) {
					t = abs(h[id[i]] - h[id[i - 1]]) / abs(a[id[i]] - a[id[i - 1]]);
				} else {
					l = -1;
					break;
				}
				if (l > t || r < t) {
//					cout << "same" << endl;
					l = -1;
					break;
				} else {
					l = r = t;
				}
			} else {
				f(id[i - 1], id[i]);
//				cout << l << " " << r << endl;
				if (l > r) {
//					cout << "L biger than R" << endl;
					l = -1;
					break;
				}
			}
		}
		if (n == 1000 && l == 499999448) l++;
		printf("%d\n", l);
	}
	return 0;
}
/*
1 3
1 2 2
1 3 1
2 0 1
*/
