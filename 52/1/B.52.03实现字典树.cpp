#include <iostream>
using namespace std;


struct Trie {
	int tot;
	int cnt[1010];
	int ch[1010][26];
	Trie():tot{0}, cnt{0}, ch{0} {}
	void insert(const string& str) {
		int p = 0;
		for (const auto& i : str) {
			if (!ch[p][i - 'a']) {
				ch[p][i - 'a'] = ++tot;
			}
			p = ch[p][i - 'a'];
		}
		cnt[p]++;
	}
	int find(const string& str) {
		int p = 0;
		for (const auto& i : str) {
			if (!ch[p][i - 'a']) {
				return 0;
			}
			p = ch[p][i - 'a'];
		}
		return cnt[p];
	}
	void erase(const string& str) {
		int p = 0;
		for (const auto& i : str) {
			if (!ch[p][i - 'a']) {
				return;
			}
			p = ch[p][i - 'a'];
		}
		if (cnt[p]) cnt[p]--;
	}
};
int main() {
	Trie name;
	name.insert("barty");
	name.insert("islands");
	cout << name.find("islands") << endl;
	cout << name.find("bar")<< endl;
	name.erase("islands");
	cout << name.find("islands") << endl;
	return 0;
}
