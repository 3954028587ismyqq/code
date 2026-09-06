#include <iostream>
#include <cstring>
#include <list>
using namespace std;
using ull = unsigned long long;

const int P = 131;

int n, q;
ull p[200010];
ull h[200010];
char str[200010];
auto f = hash<string>{};
int main() {
	cin >> n >> q;
	p[0] = 1;
	for (int i = 1; i <= n; i++) {
		cin >> str[i];
		p[i] = p[i - 1] * P;
		h[i] = h[i - 1] * P + str[i];
	}
	while (q--) {
		ull t1, t2;
		int l1, l2, r1, r2;
		cin >> l1 >> r1 >> l2 >> r2;
		t1 = h[r1] - h[l1 - 1] * p[r1 - l1 + 1];
		t2 = h[r2] - h[l2 - 1] * p[r2 - l2 + 1];
		cout << (t1 == t2 ? "Yes" : "No") << endl;
//		cout << t1 << " " << t2 << endl;
	}
	return 0;
}
