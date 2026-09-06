#include <iostream>
using namespace std;


int n, l, r;
int a[100010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> l >> r;
		a[l]++, a[r + 1]--;
	}
	for (int i = 1; i <= n; i++) {
		a[i] += a[i - 1];
		cout << a[i] << " ";
	}
	return 0;
}
