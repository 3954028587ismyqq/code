#include <iostream>
using namespace std;


int a, b, d, x, y;
int exgcd(int a, int b, int& x, int& y) {
	if (b == 0) {
		x = 1, y = 0;
		return a;
	}
	int x1, y1, gcd;
	gcd = exgcd(b, a % b, x1, y1);
	x = y1, y = x1 - a / b * y1;
	return gcd;
}
int main() {
	cin >> a >> b;
	d = exgcd(a, b, x, y);
	cout << d <<"\n";
	x = -x;
	while (x < 0 || y < 0) {
		if (x < 0) x += b / d;
		else y += a / d;
	}
	cout << x << " " << y << "\n";
	return 0;
}
