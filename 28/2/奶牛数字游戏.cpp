#include <iostream>
using namespace std;


int n;
int cnt = 0;
int main() {
	cin >> n;
	while (n != 1) {
		if (n % 2) {
			n = n * 3 + 1;
		} else {
			n = n / 2;
		}
		cnt++;
	}
	cout << cnt << endl;
	return 0;
}
