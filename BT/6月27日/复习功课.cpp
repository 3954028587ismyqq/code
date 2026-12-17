#include <iostream>
using namespace std;


int n;
int sum = 0, maxn = 0, a, b;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a >> b;
		sum += b;
		maxn = max(maxn, a - b);
	}
	cout << sum + maxn << endl;
	return 0;
}
