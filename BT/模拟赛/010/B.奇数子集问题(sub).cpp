#include <iostream>
using namespace std;


uint64_t x, y;
int main() {
	cin >> x >> y;
	if (2 * y >= x) {
		if (x & 1) cout << 1;
		else cout << 2;
		return 0;
	}
	cout << -1 << endl;
	return 0;
}
