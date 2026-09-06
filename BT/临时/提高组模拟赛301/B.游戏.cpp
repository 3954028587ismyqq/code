#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n, m, p, s1, s2;
vector<int> a, b, c;
int main() {
	cin >> n >> m;
	a.resize(n);
	for (int& x : a) cin >> x;
	for (int i = 1; i <= m; i++) {
		cin >> p;
		s1 = s2 = 0;
		for (int& x : a) {
			if (x % p) {
				b.push_back(x);
				s1 += x;
			} else {
				c.push_back(x);
				s2 += x;
			}
		}
		if (i & 1) {
			if (s1 > s2) {
				swap(b, c);
			}
		} else {
			if (s1 < s2) {
				swap(b, c);
			}
		}
		swap(a, b);
		b.clear();
		c.clear();
	}
	s1 = 0;
	for (int x : a) s1 += x;
	cout << s1 << endl;
	return 0;
}
