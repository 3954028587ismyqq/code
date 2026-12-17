#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int t, n;
string s;
vector<pair<int, int>> a;
int main() {
	cin >> t;
	while (t--) {
		a.clear();
		cin >> n;
		bool f = 1;
		for (int i = 1; i <= n; i++) {
			cin >> s;
			for (int i = 1; i < s.size(); i++) {
				if (s[i - 1] > s[i]) {
					f = 0;
					break;
				}
			}
			if (f) {
				a.emplace_back(s[0], s[s.size() - 1]);
			}
		}
		if (!f) {
			cout << 0 << endl;
			continue;
		}
		sort(a.begin(), a.end());
		f = 1;
		for (int i = 1; i < a.size(); i++) {
			if (a[i - 1].second > a[i].first) {
				f = 0;
				break;
			}
		}
		cout << f << endl;
		a.clear();
	}
	return 0;
}
