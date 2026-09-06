#include <unordered_map>
#include <unordered_set>
#include <iostream>
#include <cstring>
using namespace std;
using ull = unsigned long long;


string ss[2010];
int n, m, l, cnt;
unordered_set<string> s;
unordered_map<string, int> mp;
int main() {
	cin >> n >> m >> l;
	for (int i = 1; i <= n; i++) {
		cin >> ss[i];
		string t = " ";
		s.clear();
		for (int j = 0; j < l - 1; j++) t += ss[i][j];
		for (int j = l - 1; j < ss[i].size(); j++) {
			t.erase(t.begin());
			t.push_back(ss[i][j]);
			s.insert(t);
		}
		for (auto& it : s) {
			mp[it]++;
			if (mp[it] == m) {
				cnt++;
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
