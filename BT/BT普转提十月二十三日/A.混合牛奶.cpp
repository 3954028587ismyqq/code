#include <iostream>
using namespace std;


int x, y, z, a, b, c, t;
int move(int& i, int& j, int r) {
	t = min(i, r - j);
	i -= t, j += t;
	return t;
}
int main() {
	cin >> x >> a >> y >> b >> z >> c;
	for (int i = 1; i <= 33; i++) {
		move(a, b, y);
		move(b, c, z);
		move(c, a, x);
	}
	move(a, b, y);
	cout << a << " " << b << " " << c << endl;
	return 0;
}
