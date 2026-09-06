#include <iostream>
using namespace std;


int n, t;
int p[1000010];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		p[i] = i;
	}
	for (int i = 2; i <= n; i++) {
		if (p[i] == i) {
			for (int j = i; j <= n; j += i) {
				p[j] = p[j] / i * (i - 1);
			}
		}
	}
	uint64_t sum = 1;
	for (int i = 1; i <= n; i++) {
		sum += p[i - 1] * 2;
	}
	printf("%d\n", sum);
	return 0;
}
