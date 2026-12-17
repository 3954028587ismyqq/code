#include <iostream>
using namespace std;


int n, l, t, cnt = 0;
int main() {
	cin >> n >> l;
	for (int i = 1; i <= n; i++) {
		cin >> t;
		if (t >= l) {
			cnt++;
		}
	}
	cout << cnt << endl;
	return 0;
}
