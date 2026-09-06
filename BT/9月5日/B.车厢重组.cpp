#include <iostream>
using namespace std;


int n, sum;
int a[1010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	sum = 0;
	for (int i = 1; i <= n; i++) {
		bool f = true;
		for (int j = 1; j <= n - i; j++) {
			if (a[j] > a[j + 1]) {
				swap(a[j], a[j + 1]);
				f = false;
				sum++;
			}
		}
		if (f) break;
	}
	cout << sum << endl;
	return 0;
}
