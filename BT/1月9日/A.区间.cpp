#include <algorithm>
#include <iostream>
using namespace std;


int n, l, r;
pair<int, int> a[100010];
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		auto&[l, r] = a[i];
		scanf("%d%d", &l, &r);
	}
	sort(a + 1, a + n + 1);
	l = a[1].first;
	r = a[1].second;
	for (int i = 2; i <= n; i++) {
		if (r < a[i].first) {
			printf("%d %d\n", l, r);
			l = a[i].first;
			r = a[i].second;
		} else {
			r = max(r, a[i].second);
		}
	}
	printf("%d %d\n", l, r);
	return 0;
}
