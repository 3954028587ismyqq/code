#include <iostream>
using namespace std;


string a;
bool b[200010];
long long n, k;
long long cnt, sum;
int main() {
	cnt = sum = 0;
	cin >> n >> k >> a;
	for (long long i = 1; i <= n; i++) {
		b[i] = (a[i - 1] == '1');
		if (!b[i]) sum++;
		else sum = 0;
		if (sum >= k) {
			cnt++;
			sum = 0;
			cout << i - 1 << " ";
		}
	}
	while (cnt <= n) {
		cnt++;
		cout << n << " ";
	}
	cout << endl;
	return 0;
}
