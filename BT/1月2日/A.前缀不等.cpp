#include <algorithm>
#include <iostream>
using namespace std;


int n, x;
int a[10010];
int main() {
	cin >> n >> x;
	for (int i = 1; i <= n; i++) cin >> a[i];
	sort(a + 1, a + n + 1);
	int sum = 0;
	for (int i = 1; i <= n; i++) {
		sum += a[i];
		if (sum == x) {
			if (i == n) {
				cout << "No" << endl;
				return 0;
			}
			swap(a[i], a[i + 1]);
		}
	}
	cout << "Yes" << endl;
	for (int i = 1; i <= n; i++) {
		cout << a[i] << " ";
	}
	return 0;
}
