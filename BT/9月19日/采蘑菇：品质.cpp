#include <iostream>
using namespace std;


int n, sum;
int main() {
	cin >> n;
	for (int t, i = 1; i <= n; i++) cin >> t, sum += t * (t == i);
	cout << sum - 99 << endl;
	return 0;
}
