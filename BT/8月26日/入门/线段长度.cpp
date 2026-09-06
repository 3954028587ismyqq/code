#include <iostream>
#include <algorithm>
using namespace std;


int n;
int a[10010];
long long sum = 0;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	sort(a + 1, a + n + 1);
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			sum += a[j] - a[i];
		}
	}
	cout << sum * 2 << endl;
	return 0;
}
