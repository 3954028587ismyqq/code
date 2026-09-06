#include <algorithm>
#include <iostream>
#include <map>
using namespace std;



long long n, m, x, y;
long long st[50005][25];
map<long long, long long> id;
inline long long vis(long long l, long long r) {
	long long k;
	for (k = 0; 1 << (k + 1) <= (r - l + 1); k++);
	return min(st[l][k], st[r - (1 << k) + 1][k]);
}
int main() {
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		long long y;
		cin >> y >> st[i][0];
		id[y] = i;
	}
	for (long long j = 1; 1 << j <= n; j++) {
		for (long long i = 1; i + (1 << j) - 1 <= n; i++) {
			st[i][j] = max(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
		}
	}
	cin >> m;
	while (m--) {
		long long x, y;
		cin >> y >> x;
		if (y >= x) {
			cout << "false" << endl;
			continue;
		}
		bool kx, ky, flag;
		kx = id.count(x);
		ky = id.count(y);
		if (!kx && !ky) {
			cout << "maybe" << endl;
			continue;
		}
		long long xx, yy;
		map<long long, long long>::iterator itx, ity;
		itx = id.lower_bound(x);
		ity = id.lower_bound(y);
		if (ity == id.end()) {
			cout << "maybe" << endl;
			continue;
		}
		yy = ity -> second;
		xx = (itx == id.end() ? id.size() + 1 : itx -> second);
		if (!ky) yy--;
		long long rmq = ((yy + 1 <= xx - 1) ? vis(yy + 1, xx - 1) : 0);
		if (!ky) {
			flag = rmq <= st[xx][0];
		} else if (!kx) {
			flag = st[yy][0] >= rmq;
		} else {
			flag = st[yy][0] >= st[xx][0] && st[xx][0] >= rmq;
		}
		if (ky && kx && yy - xx == y - x) {
			cout << (flag ? "true" : "false") << endl;
		} else {
			cout << (flag ? "maybe" : "false") << endl;
		}
	}
	return 0;
}
