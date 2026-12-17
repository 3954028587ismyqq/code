#include <iostream>
using namespace std;


int n, m;
int x;
int cnt, sum;
int a[1005];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> a[i];
	}
	cnt = 0;			//漏掉的页数
	sum = 0;			//丢失的纸数
	for (int i = 1; i <= n; i += 2) {
		x = 0;
		for (int j = 1; j <= m; j++) {
			if (a[j] == i || a[j] == i + 1) {
				x++;
			}
		}
		if (x) {
			cnt += 2 - x;
		} else {
			sum++;
		}
	}
	cout << sum << endl << cnt<< endl;
	return 0;
}
