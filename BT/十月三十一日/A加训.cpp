#include <iostream>
using namespace std;


int a, b, k, cnt;
int main() {
	cin >> a >> b >> k;
	cnt = 0;
	while (a < b) {
		a = max(a + k, a * k);
		cnt++;
	}
	cout << cnt << endl;
	return 0;
}
