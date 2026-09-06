#include <iostream>
using namespace std;


int n, cnt = 0, k = 1;
int a[105];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) {
		if (a[i] < a[i - 1]) {
			cnt += (i - k);
			k = i;
		}
	}
	cout << cnt << endl;
	return 0;
}
