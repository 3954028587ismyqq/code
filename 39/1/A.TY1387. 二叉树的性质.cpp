#include<iostream>
#include<cstring>
using namespace std;
int n, a, b;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int x = 0, y = 0;
		cin >> a >> b;
		while (a != b) {
			if (a > b) {
				x += a / b;
				a %= b;
				if (a == 0) {
					x --;
					a = b;
				}
			}
			if (b > a) {
				y += b / a;
				b %= a;
				if (b == 0) {
					y --;
					b = a;
					
				}
			}
		}
		cout << "Scenario #" << i << ":\n" << x << ' ' << y << endl << endl;
	}
	return 0;
}
