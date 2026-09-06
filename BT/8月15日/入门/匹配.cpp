#include <iostream>
using namespace std;



unsigned long long n, cnt;
string a, b;
int main() {
	cin >> a >> n;
	cnt = 0;
	for (unsigned long long i = 1; i <= n; i++) {
		cin >> b;
		if (a.size() != b.size()) continue;
		cnt++;
		for (size_t j = 0; j <= a.size(); j++) {
			if (a[j] == '?') continue;
			if (a[j] != b[j]) {
				cnt--;
				break;
			}
		}
	}
	cout << cnt << endl;
	return 0;
}
