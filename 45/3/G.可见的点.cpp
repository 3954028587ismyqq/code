#include <iostream>
using namespace std;


int n, t;
int p[1000010];
int main() {
	for (int i = 1; i <= 1010; i++) {
		p[i] = i;
	}
	for (int i = 2; i <= 1010; i++) {
		if (p[i] == i) {
			for (int j = i; j <= 1010; j += i) {
				p[j] = p[j] / i * (i - 1);
			}
		}
	}
	cin >> t;
	for (int i = 1; i <= t; i++) {
		cin >> n;
		uint64_t sum = 1;
		for (int i = 1; i <= n; i++) {
			sum += p[i] * 2;
		}
		printf("%d %d %d\n", i, n, sum);
	}
	return 0;
}
