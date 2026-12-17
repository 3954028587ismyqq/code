#include <iostream>
using namespace std;


int n, cnt;
int main() {
	cin >> n;
	cnt = n;
	while (n >= 3) {
		cnt += n / 3;
		n = n / 3 + n % 3;
	}
	cout << cnt << endl;
	return 0;
}
