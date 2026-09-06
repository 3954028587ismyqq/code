#include <iostream>
using namespace std;


int n;
int p[2000010];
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
	uint64_t sum = 0;
	for (int i = 2; i <= n; i++) {
		sum += p[i];
	}
	cout << sum << endl;
	return 0;
}
