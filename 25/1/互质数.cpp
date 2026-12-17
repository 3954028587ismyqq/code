#include <algorithm>
#include <iostream>
using namespace std;


int n, cnt = 0;
int v[605];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> v[i];
	}
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			if (__gcd(v[i], v[j]) == 1) {
				cnt++;
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
