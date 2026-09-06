#include <iostream>
using namespace std;


unsigned long long n, m, cnt;
unsigned long long a[100010];
int main() {
	cin >> n >> m;
	for (unsigned long long i = 1; i <= n; i++) {
		cin >> a[i];
	}
	cnt = 0;
	for (unsigned long long i = 1; i <= n; i++) {
		if (a[i + 1] > a[i]) { // 如果明天会上涨
			cnt += m / a[i]; // 全部买入
			m %= a[i];
		} else { // 如果明天会下跌/不变
			m += cnt * a[i]; // 全部卖出
			cnt = 0;
		}
	}
	cout << m << endl;
	return 0;
}
