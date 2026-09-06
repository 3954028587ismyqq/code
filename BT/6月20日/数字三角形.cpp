#include <iostream>
using namespace std;


int n;
int a[2000][2000];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= i; j++) {
			cin >> a[i][j];
		}
	}
	for (int i = n - 1; i >= 1; i--) { //µπ–ÚDP
		for (int j = 1; j <= i; j++) {
			a[i][j] += max(a[i + 1][j], a[i + 1][j + 1]);
		}
	}
	cout << a[1][1] << endl;
	return 0;
}
