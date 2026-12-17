#include <unordered_set>
#include <iostream>
#include <vector>
using namespace std;


int n, k, ans;
unordered_set<int> s;
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		int t;
		cin >> t;
		s.insert(t);
	}
	int t = 0;
	for (int i = 1; i <= k + 1; i++) {
		while (s.find(t) != s.end()) {
			t++;
		}
		ans = t;
		t++;
	}
	cout << ans << endl;
	return 0;
}
