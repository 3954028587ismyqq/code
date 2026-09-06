/*
#include <unordered_map>
#include <iostream>
using namespace std;


long long n, sum;
unordered_map<unsigned long long, bool> mp;
int main() {
	cin >> n;
	sum = n;
	for (long long i = 2; i <= n / i; i++) {
//		cout << i << "\r";
		if (mp[i]) continue;
		long long a = i * i;
		while (a <= n) {
			mp[a] = 1;
			a *= i;
			sum--;
		}
	}
	cout << sum << endl;
	return 0;
}
*/
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

int main() {
	long long n;
	cin >> n;
	if (n < 4) {
		cout << n << endl;
		return 0;
	}
	int kmax = 0;
	for (long long tmp = 1; tmp <= n; tmp <<= 1, kmax++);
	kmax--;
	
	vector<long long> f(kmax + 1, 0);
	for (int k = kmax; k >= 2; k--) {
		long long low = 1, high = (k == 2) ? (long long)sqrt(n) + 1 : (long long)pow(n, 1.0 / k) + 10;
		long long m = 1;
		while (low <= high) {
			long long mid = (low + high) / 2;
			long long p = 1;
			bool overflow = false;
			for (int i = 0; i < k; i++) {
				if (p > n / mid) {
					overflow = true;
					break;
				}
				p *= mid;
			}
			if (overflow || p > n) high = mid - 1;
			else {
				m = mid;
				low = mid + 1;
			}
		}
		f[k] = m - 1;
		for (int j = 2; j * k <= kmax; j++) {
			f[k] -= f[j * k];
		}
	}
	long long T = 0;
	for (int k = 2; k <= kmax; k++) T += f[k];
	cout << n - T << endl;
	return 0;
}

