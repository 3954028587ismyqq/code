#include <iostream>
using namespace std;


long long x, y, minn;
int main() {
	cin >> x >> y;
	minn = 1e9;
	for (int i = 1; i <= 31; i++) {
		minn = min(minn, i + abs(x - y));
		x *= 2;
	}
	cout << minn - 1 << endl;
	return 0;
}
