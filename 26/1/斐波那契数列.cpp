#include <iostream>
using namespace std;

const int N = 1e3;
typedef long long ll;


ll f[N];
int n;
int main() {
	cin >> n;
	f[1] = 1;
	for (int i = 2; i <= n; i++) {
		f[i] = f[i - 1] + f[i - 2];
	}
	cout << f[n] << endl;
	return 0;
}
