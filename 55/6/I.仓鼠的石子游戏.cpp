#include <iostream>
using namespace std;


int t, n, x, c;
int main() {
	cin >> t;
	while (t--) {
		c = 0;
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> x;
			if (x == 1) c++;
		}
		cout << (c & 1 ? "rabbit" : "hamster") << "\n";
	}
	return 0;
}
