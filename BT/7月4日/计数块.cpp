#include <iostream>
#include <algorithm>
#include <unordered_map>
using namespace std;


int n;
int a[3010];
unordered_map<int, bool> mp;
int main() {
	cin >> n;
	a[1] = 1;
	mp[1] = true;
	for (int i = 2; i <= n; i++) {
		if (a[i - 1] - i >= 1 && !mp[a[i - 1] - i]) {
			a[i] = a[i - 1] - i;
			mp[a[i - 1] - i] = true;
		} else {
			a[i] = a[i - 1] + i;
			mp[a[i - 1] + i] = true;
		}
	}
	sort(a + 1, a + n + 1);
	for (int i = 1; i <= n; i++) {
		cout << a[i] << " ";
	}
	cout << endl;
	return 0;
}
