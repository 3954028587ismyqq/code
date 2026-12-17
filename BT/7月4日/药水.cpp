#include <iostream>
using namespace std;


int n, a, b, p;
int main() {
	cin >> n >> a >> b;
	for (int i = 1; i <= n; i++) {
		cin >> p;
		if (p >= b - a) {
			cout << i << endl;
			return 0;
		}
	}
	return 0;
}
