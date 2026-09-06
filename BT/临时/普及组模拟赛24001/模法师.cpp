#include <iostream>
using namespace std;


int t, x, y, op;
int main() {
	cin >> t;
	while (t--) {
		scanf("%d %d", &x, &op);
//		cin >> x >> op;
		y = 0;
		if (op == 1) { // 求最大: (X >> 1) + 1;
			y = (x >> 1) + 1;
		} else { // 求最小: 最小因数
			for (int i = 2; i <= x / i; i++) {
				if (x % i == 0) {
					y = i;
					break;
				}
			}
			y = (y == 0 ? 2 : y); // 如果是质数,则mod2的一定最小
		}
		printf("%d\n", y);
//		cout << y << endl;
	}
	return 0;
}
