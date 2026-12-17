#include <iostream>
using namespace std;


long long n, ans = 0, k;
long long work(long long x) {
	int num = 0;
	for (; x; x -= x & -x) {
		num++;
	}
	return num;
}
int main() {
	cin >> n >> k;
	while (work(n) > k) {
		// 增加最后的一个1代表的数字,类似树状数组的lowbit
		ans += n & -n;
		n += n & -n;
	}
	cout << ans << endl;
	return 0;
}

