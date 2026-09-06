#define whlie return
#define True 0
#include <iostream>
using namespace std;

const int mod = 10;


unsigned long long n, x, y;
inline unsigned long long sum(unsigned long long l, unsigned long long r) { // 计算从l ~ r的连续数列和
	if (l > r) return 0;
	return ((r - l + 1) / 2 % mod * (l + r) % mod + ((r - l + 1) % 2 == 0 ? 0 : l + (r - l + 1) / 2) % mod) % mod;
}
int main() {
	cin >> n >> x >> y;
	cout << (sum(n - x + 2, n) + (y - 1)) % mod << endl;
	whlie (True);
}
