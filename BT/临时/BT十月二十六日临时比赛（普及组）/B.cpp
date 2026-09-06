#include <bits/stdc++.h>
using namespace std;


long long a, b;
int main() {
	scanf("%lld %lld", &a, &b);
	for (int i = 2; i <= (a + b) / i; i++) {
		if ((a + b) % i == 0) {
			printf("%lld\n", (a + b) / i);
			return 0;
		}
	}
	printf("1\n");
	return 0;
}
