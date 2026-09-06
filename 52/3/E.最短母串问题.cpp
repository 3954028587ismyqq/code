#include <iostream>
using namespace std;


int n;
string s;
namespace Tire {
	int tot = 0;
	int ch[1500][26];
	string path[1500];
	void insert(const string& s) {
		int p = 0;
		for (const char& c : s) {
			if (!ch[p][c - 'a']) {
				ch[p][c - 'a'] = ++tot;
				// 被反超,说明不是最后
				if (path[p].size()) {
					path[p].clear();
				}
			}
			p = ch[p][c - 'a'];
		}
		// 记录路径上的所有字符
		if (p == tot && path[p].empty()) {
			path[p] = s;
		}
		
	}
	void traverse(const int& u = 0) {
		if (!path[u].empty()) {
			cout << path[u];
			return;
		}
		for (int i = 0; i < 26; i++) {
			if (ch[u][i]) {
				traverse(ch[u][i]);
			}
		}
	}
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> s;
		Tire::insert(s);
	}
	Tire::traverse();
	return 0;
}
