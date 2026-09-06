#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;


int n, cnt = 0;
int main() {
	cin >> n;
	vector<int> v(n);
	for (int& i : v) {
		cin >> i;
	}
	sort(v.rbegin(), v.rend());
	for (int i = 1; i <= n; i++) {
		if (i - 1 > v[i]) break;
		cnt++;
	}
	cout << cnt << endl;
	return 0;
}
