#include <iostream>
#include <algorithm>
using namespace std;


long long n;
struct p {
	long long id;
	long long x, y, z;
	long long val;
	void f() {
		if (z >= 3) {
			y += z / 3;
			z %= 3;
		}
		if (y >= 3) {
			x += y / 3;
			y %= 3;
		}
		val = 18 * x + 3 * y + z;
	}
} a[1000010];
bool temp(p a, p b) {
	if (a.val != b.val) return a.val > b.val;
	return a.id < b.id;
}
int main() {
	cin >> n;
	for (long long i = 1; i <= n; i++) {
		a[i].id = i;
		cin >> a[i].z >> a[i].y >> a[i].x;
		a[i].f();
	}
	sort(a + 1, a + n + 1, temp);
	for (long long i = 1; i <= n; i++) {
		cout << a[i].id << " ";
	}
	return 0;
}
