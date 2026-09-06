#include <bits/stdc++.h>
using namespace std;


int t;
long long a, b;
int main() {
	scanf("%d", &t);
	while (t--) {
		scanf("%lld %lld", &a, &b);
		if (a > b) swap(a, b);
		if (a * b >= 0) {
			printf("%lld\n", min({abs(a), abs(b), abs(a - b)}));
		} else {
			printf("0\n");
		}
	}
	return 0;
}
