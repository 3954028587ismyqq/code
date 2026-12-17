#include <algorithm>
#include <iostream>
using namespace std;


int n, t1, t2;
int cnt = 0;
int main() {
	cin >> n;
	cin >> t2;
	for (int i = 1; i < n; i++) {
		cin >> t1;
		if (__gcd(t1, t2) != 1) {
			cnt++;
		}
		t2 = t1;
	}
	cout << cnt << endl;
	return 0;
}
/*

先判断相邻两数是否互质 O(n * log(n))
如果不是
	cnt加一
输出cnt


*/
