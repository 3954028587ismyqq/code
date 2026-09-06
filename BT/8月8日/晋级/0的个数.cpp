#include <iostream>
using namespace std;


long long p[] {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000, 10000000000, 100000000000, 1000000000000, 10000000000000, 100000000000000, 1000000000000000};
long long n, sum = 0;;
int main() {
	cin >> n;
	for (int i = 1; i <= 15; i++) {
		if (n < p[i]) break;
		if (i >= 2) {
			if (n % p[i] >= p[i - 1] - 1) { // 如果大于最大下一位:109
				sum += n / p[i] * p[i - 1]; // 可以获得所有中间0: 100 ~ 109, 1000 ~ 1099
			} else { // 否则
				sum += (n / p[i] - 1) * p[i - 1]; // 先加上已满的
				sum += n % p[i - 1] + 1; // 再加上剩下的
			}
		} else {
			sum += n / p[i];
		}
	}
	cout << sum << endl;
	return 0;
}
/*

cin >> m;
for (int n = 1; n <= m; n++) {
string s = "";
for (int i = 1; i <= n; i++) {
s += to_string(i);
}
int cnt = 0;
for (char ch : s) {
if (ch == '0') cnt++;
}
cout << n << ": " << cnt << endl;
a = cnt;
}
*/
