#include <iostream>
using namespace std;


int n;
size_t a[1000010];
void func(int n) {
	for (int i = 2; i <= n / i; i++) {
		while (n % i == 0) {
			a[i]++;
			n /= i;
		}
	}
	if (n > 1) a[n]++;
}
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		func(i);
	}
	for (int i = 2; i <= n; i++) {
		if (a[i]) {
			printf("%d %d\n", i, a[i]);
		}
	}
	return 0;
}
