#include <algorithm>
#include <iostream>
using namespace std;

const double EPS = 1e-4;


int n;
double a[50010];
bool checkl(double pos, double r) {
	int i = upper_bound(a + 1, a + 1 + n, pos) - a - 1;
	while (r > 0) {
		int last = i;
		while (i >= 1 && pos - r <= a[i])
			--i;
		if (last == i)
			return 0;
		
		if (i < 1)
			break;
		pos = a[++i];
		r--;
	}
	if (i >= 1)
		return 0;
	else
		return 1;
}

bool checkr(double pos, double r) {
	int i = lower_bound(a + 1, a + 1 + n, pos) - a;
	while (r > 0) {
		int last = i;
		while (i <= n && pos + r >= a[i])
			++i;
		if (i == last)
			return 0;
		if (i > n)
			break;
		pos = a[--i];
		r--;
	}
	if (i <= n)
		return 0;
	else
		return 1;
}

bool check(double R) {
	double l = a[1], r = a[n];
	while (r - l > EPS) {
		double mid = (l + r) / 2;
		if (checkl(mid, R)) {
			l = mid;
		} else {
			r = mid;
		}
	}
	return checkr(l, R);
}

int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + 1 + n);
	double l = 0, r = 5e8;
	while (r - l > EPS) {
		double mid = (l + r) / 2;
		if (check(mid)) {
			r = mid;
		} else {
			l = mid;
		}
	}
	printf("%.1lf\n", l);
	return 0;
}

