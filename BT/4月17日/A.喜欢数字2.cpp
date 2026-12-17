#include <iostream>
using namespace std;


uint64_t n;
string ans{};
int main() {
	cin >> n;
	n--;
	if (!n) {
		cout << 0 << endl;
		return 0;
	}
	while (n) {
		ans = char(n % 5 * 2 + '0') + ans;
		n /= 5;
	}
	cout << ans << endl;
	return 0;
}
