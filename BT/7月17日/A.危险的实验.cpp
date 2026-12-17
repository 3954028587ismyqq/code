#include <iostream>
#include <algorithm>
using namespace std;


int n, sum;
int a[1000010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum += a[i];
	}
	sort(a + 1, a + n + 1);
	for (int i = n - 2; i >= 1; i -= 3) {
		sum -= a[i];
	}
	cout << sum << endl;
	return 0;
}
