#include <cmath>
#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;



int t, n;
long long a[100010], ans;
vector<pair<long long, int>> p, s;
void f(int l, int r) {
	if (l == r) {
		ans = max(ans, a[l]);
		p.clear();
		s.clear();
		p.push_back(make_pair(a[l], l));
		s.push_back(make_pair(a[l], l));
		return;
	}
	int mid = (l + r) >> 1;
	f(l, mid);
	vector<pair<long long, int>> pl = p, sl = s;
	f(mid + 1, r);
	vector<pair<long long, int>> pr = p, sr = s;
	p = pl;
	s = sr;
	for (auto&& v : pr) {
		if (v.first % p.back().first == 0) {
			p.back().second = v.second;
		} else {
			p.push_back(make_pair(__gcd(v.first, p.back().first), v.second));
		}
	}
	for (auto&& v : sl) {
		if (v.first % s.back().first == 0) {
			s.back().second = v.second;
		} else {
			s.push_back(make_pair(__gcd(v.first, s.back().first), v.second));
		}
	}
	for (auto&& i : sl) {
		for (auto&& j : pr) {
			ans = max(ans, __gcd(i.first, j.first) * (j.second - i.second + 1));
		}
	}
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		ans = 0;
		for (int i = 1; i <= n; i++ ) {
			cin >> a[i];
		}
		f(1, n);
		cout << ans << endl;
	}
	return 0;
}

