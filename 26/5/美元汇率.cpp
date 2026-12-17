#include <iostream>
using namespace std;


int n, t1, t2;
double a[105];
double sum;
int main() {
	cin >> n;
	sum = 100;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		a[i] /= 100;
	}
	t1 = t2 = 0;
	while (max(t1, t2) < n) {
//		printf("t1:%d\tt2:%d\n", t1, t2);
		t1 = max(t1, t2) + 1;
		while (a[t1] <= a[t1 + 1] && t1 < n) {
			t1++;
		}
		t2 = max(t1, t2) + 1;
		while (a[t2] >= a[t2 + 1] && t2 < n) {
			t2++;
		}
		sum = sum * a[t1] / a[t2];
	}
	printf("%.2lf", sum);
	return 0;
}
