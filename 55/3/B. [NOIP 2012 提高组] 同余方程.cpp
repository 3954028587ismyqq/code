#include <iostream>
#include <numeric>
using namespace std;


int64_t a, b, x, y;
int64_t exgcd(int64_t a, int64_t b, int64_t& x, int64_t& y) {
	if (!b) {
		x = 1, y = 0;
		return a;
	}
	int64_t d = exgcd(b, a % b, y, x);
	y -= a / b * x;
	return d;
}
int main() {
	cin >> a >> b;
	exgcd(a, b, x, y);
	cout << (x % b + b) % b << endl;
	return 0;
}
