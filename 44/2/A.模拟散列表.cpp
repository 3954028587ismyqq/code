#include <iostream>
#include <list>
using namespace std;


char op;
int n, t;
list<int> h[200010];
auto f = hash<int>{};
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> op >> t;
		if (op == 'I') {
			h[f(t) % 200000].push_back(t);
		} else {
			for (auto& it : h[f(t) % 200000]) {
				if (it == t) {
					cout << "Yes" << endl;
					goto pass;
				}
			}
			cout << "No" << endl;
			pass:;
		}
	}
	return 0;
}
