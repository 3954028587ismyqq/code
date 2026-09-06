#include <iostream>
using namespace std;


long long n, last;
long long a[100010];
long long sum1, sum2;
int main() {
	cin >> n;
	sum1 = sum2 = 0;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		sum1 += a[i];
		if ((i & 1) == 0) sum2 += a[i];
	}
	last = (sum1 >> 1) - sum2;
	cout << (last << 1) << " ";
	for (int i = 2; i <= n; i++) {
		last = a[i - 1] - last;
		cout << (last << 1) << " ";
	}
	cout << endl;
	return 0;
}
