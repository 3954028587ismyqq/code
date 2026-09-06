#include <iostream>
#include <numeric>
using namespace std;


unsigned long long t, n, m;
int main() {
	scanf("%lld", &t);
	while (t--) {
		scanf("%lld%lld", &n, &m);
		printf("%lld\n", lcm(n, m));
	}
	return 0;
}
