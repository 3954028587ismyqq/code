#include <iostream>
using namespace std;


int n, m, n1, n0;
int main() {
	cin >> n >> m;
	n1 = m;
	n0 = n - m;
	while (n1 + n0) {
		if (n1 >= 2 && n0 >= 1) {
			n1 -= 2;
			n0--;
			cout << "110";
		} else if (n1 >= 1 && n0 >= 1) {
			n1--, n0--;
			cout << "10";
		} else if (n0 == 0){
			for (int i = 1; i <= n1; i++) {
				cout << "1";
			}
			n1 = 0;
		} else if (n1 == 0){
			for (int i = 1; i <= n0; i++) {
				cout << "0";
			}
			n0 = 0;
		}
	}
	cout << endl;
	return 0;
}
