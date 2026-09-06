#include <iostream>
#include <cstring>
#include <queue>
using namespace std;


namespace AC {
	int tot;
	long long cnt[2600010];
	int fail[2600010];
	int ch[2600010][26];
	void init() {
		tot = 0;
		memset(ch, 0, sizeof(ch));
		memset(cnt, 0, sizeof(cnt));
		memset(fail, 0, sizeof(fail));
	}
	void insert(string s) {
		int p = 0;
		for (char c : s) {
			if (!ch[p][c - 'a']) {
				ch[p][c - 'a'] = ++tot;
			}
			p = ch[p][c - 'a'];
		}
		cnt[p]++;
	}
	void build() {
		queue<int> q;
		for (int i = 0; i < 26; i++) {
			if (ch[0][i]) {
				q.push(ch[0][i]);
			}
		}
		while (!q.empty()) {
			int u = q.front();
			q.pop();
			for (int i = 0; i < 26; i++) {
				if (ch[u][i]) {
					fail[ch[u][i]] = ch[fail[u]][i];
					q.push(ch[u][i]);
				} else ch[u][i] = ch[fail[u]][i]; // Trie图优化
			}
		}
	}
	int find(string s) {
		int p = 0, res = 0;
		for (char c : s) {
			p = ch[p][c - 'a'];
			for (int i = p; i; i = fail[i]) {
				res += cnt[i];
				cnt[i] = 0;
			}
		}
		return res;
	}
}
int t, n;
string p;
int main() {
	cin >> t;
	for (int i = 1; i <= t; i++) {
		AC::init();
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> p;
			AC::insert(p);
		}
//		for (int i = 0; i <= AC::tot; i++) {
//			for (int j = 0; j < 26; j++) {
//				if (AC::ch[i][j]) {
//					cout << i << " " << AC::ch[i][j] << " " << char('a' + j) << endl;
//				}
//			}
//		}
//		cout << endl;
		AC::build();
//		for (int i = 0; i <= AC::tot; i++) {
//			for (int j = 0; j < 26; j++) {
//				if (AC::ch[i][j]) {
//					cout << i << " " << AC::ch[i][j] << " " << char('a' + j) << endl;
//				}
//			}
//		}
//		cout << endl;
//		for (int i = 0; i <= AC::tot; i++) {
//			cout << i << " " << AC::cnt[i] << endl;
//		}
//		cout << endl;
//		for (int i = 0; i <= AC::tot; i++) {
//			cout << i << " " << AC::fail[i] << endl;
//		}
//		cout << endl;
		cin >> p;
		cout << AC::find(p) << endl;
	}
	return 0;
}
