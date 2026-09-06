#include <iostream>
using namespace std;


int n;
int p[10010];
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
	for (int i = 1; i <= n; i++) {
		printf("%d:%d\n", i, p[i]);
	}
	return 0;
}
