#include <iostream>
#include <unordered_set>
using namespace std;


int n, a[3010];
unordered_set<int> s;
int main() {
	while (cin >> n) {
		int now, last;
		cin >> last;
		for (int i = 1; i < n; i++) {
			cin >> now;
			s.insert(abs(now - last));
			if (0 >= abs(now - last) || abs(now - last) >= n) s.clear();
			last = now;
		}
		cout << ((int)s.size() == n - 1 ? "YES" : "NO") << endl;
		s.clear();
	}
	return 0;
}
