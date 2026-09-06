#include <iostream>
#include <unordered_map>
using namespace std;


int n, k;
int a[500005], s[500005];
unordered_map<int, int> t;
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) cin >> a[i];
	t[0] = 0;
	int last = 0, ans = 0;
	for (int i = 1; i <= n; i++) {
		s[i] = s[i - 1] ^ a[i];
		int tar = s[i] ^ k;
		if (t.count(tar) && t[tar] >= last) {
			ans++;
			last = i;
		}
		t[s[i]] = i;
	}
	cout << ans << endl;
	return 0;
}

