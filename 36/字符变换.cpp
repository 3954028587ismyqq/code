#include <iostream>
#include <cstring>
#include <map>
using namespace std;


int ans;
map<string, string> mp;
string e;
void dfs(const string& s, int dep) {
	if (s == e) {
		ans = dep;
		return;
	}
	if (dep >= ans) {
		return;
	}
	for (int i = 0; i < (int)s.size(); i++) {
		for (int j = i; j < (int)s.size(); j++) {
			if (mp.find(s.substr(i, j - i)) != mp.end()) {
				s.replace(i, j - i, (string)mp[s.substr(i, j - i)]);
			}
		}
	}
}
