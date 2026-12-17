#include <iostream>
using namespace std;


int n, m;
int l, r, k;
char a[2010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> a[i];
	l = 1, r = n, m = 80;
	while (l <= r) {
		k = 0;
		while (a[l + k] == a[r - k]) k++;
		if (a[l + k] < a[r - k]) cout << a[l++];
		else if (a[l + k] > a[r - k]) cout << a[r--];
		if (!m--) {
			cout << "\n";
			m = 80;
		}
	}
	return 0;
}
