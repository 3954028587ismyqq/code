#include <iostream>
using namespace std;


long long n, v;
long long a[30], f[200000];
int main() {
	cin >> n >> v;
	for (long long i = 1; i <= n; i++) {
		cin >> a[i];
	}
	f[0] = 1;
	for (long long i = 1; i <= n; i++) {
		for (long long j = a[i]; j <= v; j++) {
			f[j] += f[j - a[i]];
		}
	}
	cout << f[v] << endl;
	return 0;
}
