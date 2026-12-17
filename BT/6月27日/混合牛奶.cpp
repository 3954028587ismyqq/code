#include <iostream>
using namespace std;


int j = 0;
int m[5], c[5];
void move(int x, int y) {
	c[y] = c[y] + c[x];
	c[x] = max(0, c[y] - m[y]);
	c[y] = min(c[y], m[y]);
}
void move(int x) {
	if (x == 0) {
		move(1, 2);
	} else if (x == 1) {
		move(2, 3);
	} else if (x == 2) {
		move(3, 1);
	}
}
int main() {
	for (int i = 1; i <= 3; i++) {
		cin >> m[i] >> c[i];
	}
	for (int i = 1; i <= 100; i++) {
		move(j);
		j = (j + 1) % 3;
	}
	for (int i = 1; i <= 3; i++) {
		cout << c[i] << endl;
	}
	return 0;
}
