#include <unordered_set>
#include <iostream>
using namespace std;


int n, m;
int a[1000010];
unordered_set<int> s;
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= m; i++) {
		int l, r, f = 1;
		cin >> l >> r;
		for (int j = l; j <= r; j++) {
			if (s.find(a[j]) != s.end()) {
				f = 0;
				break;
			}
			s.insert(a[j]);
		}
		cout << f << endl;
	}
	return 0;
}
