#include <algorithm>
#include <iostream>
using namespace std;


struct p {
	long long v = 0;
	long long i = 0;
};
long long r, c, k, n, x, y;
p a[55];
long long id[55];
int main() {
	cin >> r >> c >> k >> n;
	for (long long i = 1; i <= n; i++) {
		cin >> x >> y;
		a[x].v++;
		a[x].i = x;
	}
	sort(a + 1, a + r + 1, [](p a, p b){
		return a.v > b.v;
	});
	long long sum = 0;
	for (long long i = 1; i <= k; i++) {
		sum += a[i].v;
		id[i] = a[i].i;
	}
	sort(id + 1, id + k + 1);
	cout << sum << endl;
	for (long long i = 1; i <= k; i++) {
		cout << id[i] << " ";
	}
	cout << endl;
	return 0;
}
