#include <unordered_map>
#include <iostream>
using namespace std;


int n;
int a, b;
int l[10010];
unordered_map<int, int> mp;
int main() {
	cin >> a >> b >> n;
	for (int i = 1; i <= n; i++) {
		mp[a] = i;
		l[i] = a / b;
		a = a % b * 10;
		if (a == 0) {
			cout << -1 << endl;
			return 0;
		}
		if (mp[a]) {
			for (int j = mp[a]; j <= i; j++) {
				cout << l[j];
			}
			cout << endl;
			return 0;
		}
	}
	cout << 0 << endl;
	return 0;
}
