#include <iostream>
#define endl '\n'
using namespace std;


int n, maxn;
int cnt[30];
string s;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	while (n--) {
		cin >> s;
		for (int i = 0; i < 30; i++) {
			cnt[i] = 0;
		}
		for (int i = 0; i < s.size(); i++) {
			cnt[s[i] - 'a']++;
		}
		maxn = 0;
		for (int i = 0; i < 26; i++) {
			maxn = max(maxn, cnt[i]);
		}
		if (maxn > (s.size() >> 1)) {
			cout << (maxn << 1) - s.size() << endl;
		} else {
			cout << (s.size() & 1) << endl;
		}
	}
	return 0;
}
