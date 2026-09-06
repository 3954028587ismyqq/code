#include <iostream>
#include <algorithm>
using namespace std;


struct p {
	int a, b;
};
p a[200005];
int dd[200005];
int n, ans = 0;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].a >> a[i].b;
	}
	sort(a + 1, a + n + 1, [](auto a, auto b) {
		if (a.a == b.a) return a.b < b.b;
		return a.a < b.a;
	});
	for (int i = 1; i <= n; i++) {
		if (a[i].b  >= dd[ans]) {
			ans++;
			dd[ans] = a[i].b;
		} else {
			int *x = upper_bound(dd + 1, dd + ans + 1, a[i].b);
			*x = a[i].b;
		}
	}
	cout << ans << endl;
	return 0;
}

