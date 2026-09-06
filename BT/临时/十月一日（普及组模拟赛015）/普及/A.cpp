#include <iostream>
#include <cstring>
using namespace std;


int t, n, m;
int a[100010];
int f[100010];
int main() { // O(t * n)
	cin >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			cin >> a[i];
		}
		int p = -1;
		bool quit = false;
		memset(f, -1, sizeof(f));
		for (int i = 1; i <= n; i++) {
			bool b;
			cin >> b;
			if (quit) continue;
			if (f[a[i]] == -1) f[a[i]] = b;
			if (f[a[i]] != b) {
				quit = true;
//				cout << "quit: one no same" << endl;
			} else if (b) {
				if (p == -1) {
					p = a[i];
				} else if (p != a[i]) {
					quit = true;
//					cout << "quit: many country" << endl;
				}
			}
		}
		if (quit) {
			cout << "^v^" << endl;
		} else if (p == -1) {
			cout << ">-<" << endl;
		} else {
			cout << p << endl;
		}
	}
	return 0;
}
