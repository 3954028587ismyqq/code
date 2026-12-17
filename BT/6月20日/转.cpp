#include <iostream>
using namespace std;


int n;
char a[30][30];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			cin >> a[i][j];
		}
	}
	for (int i = 1; i <= n; i++) {
		for (int j = n; j >= 1; j--) {
			cout << a[j][i];
		}
		cout << endl;
	}
	return 0;
}
