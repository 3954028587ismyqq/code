#include <iostream>
#include <algorithm>
using namespace std;


int n, k;
struct p{
	int v;
	int id;
};
bool cmp(p a, p b) {
	if (a.v == b.v) return a.id < b.id;
	return a.v < b.v;
}
int c[10], d[10], e[10];
p a[10], b[10];
int ap, bp;
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> e[i];
		a[i].v = e[i];
		a[i].id = i;
	}
	for (int i = 1; i <= k; i++) {
		cin >> b[i].v;
		b[i].id = i;
	}
	if (k > n) {
		cout << -1 << endl;
		return 0;
	}
	sort(a + 1, a + n + 1, cmp);
	sort(b + 1, b + k + 1, cmp);
	ap = bp = 1;
	while(true) {
		if (bp > k) {
			break;
		} else if (ap > n) {
			cout << -1 << endl;
			return 0;
		}
		while (a[ap].v < b[bp].v) {
			ap++;
			if (ap > n) {
				cout << -1 << endl;
				return 0;
			}
		}
		c[b[bp].id] = a[ap].id;
		d[a[ap].id] = b[bp].id;
		ap++;
		bp++;
	}
	int ti, minn;
	for (int i = 1; i <= n; i++) {
		ti = i;
		minn = c[i];
		for (int j = i + 1; j <= n; j++) {
			if (c[j] < c[i] && min(e[c[i]], e[c[j]]) > max(b[d[a[i].id]].v, b[d[a[j].id]].v)) {
				if (c[j] < minn) {
					minn = c[j];
					ti = j;
				}
			}
			swap(c[i], c[ti]);
		}
	}
	for (int i = 1; i <= n; i++) {
		cout << c[i] << " ";
	}
	cout << endl;
	return 0;
}
