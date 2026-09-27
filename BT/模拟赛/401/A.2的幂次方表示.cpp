#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;


int t;
vector<int> a, b;
unordered_map<int, string> mp;
string f(const int& x) {
	if (mp.find(x) != mp.end()) {
		return mp[x];
	}
	int t = log2(x);
	string ans = "", tmp;
	while (t >= 0) {
		if (x & (1 << t)) {
			if (t == 1) tmp = "2";
			else tmp = "2(" + f(t) + ")";
			if (ans.empty()) ans = tmp;
			else ans = ans + "+" + tmp;
		}
		t--;
	}
	return mp[x] = ans;
}
int main() {
	mp[0] = "0";
	mp[1] = "2(1)";
	mp[2] = "2";
	while (cin >> t) {
		a.push_back(t);
	}
	a.reserve(a.size());
	while (true) {
		for (int i = a.size() - 1; i >= 1; i--) {
			a[i - 1] += (a[i] % 2) * 10;
			a[i] /= 2;
			if (i == a.size() - 1 && a[i] == 0) a.pop_back();
		}
		b.push_back(a[0] % 2);
		a[0] /= 2;
		if (a.size() == 1 && a[0] == 0) break;
	}
	string ans = "", tmp;
	for (int i = b.size() - 1; i >= 0; i--) {
//		cout << b[i];
		if (b[i] == 1) {
			if (i == 1) tmp = "2";
			else tmp = "2(" + f(i) + ")";
			if (ans.empty()) ans = tmp;
			else ans = ans + "+" + tmp;
		}
	}
	cout << ans << endl;
	return 0;
}
