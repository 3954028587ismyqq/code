#include <iostream>
using namespace std;


int p[20];
int n, m, c;
int64_t ans, t;
int main() {
	cin >> n >> m;
	for (int i = 0; i < m; i++) {
		cin >> p[i];
	}
	for (int i = 1; i < (1 << m); i++) {
		t = 1, c = -1;
		for (int j = 0; j < m; j++) {
			if (i & (1 << j)) {
				t *= p[j];
				c = -c;
			}
		}
		
		ans += c * n / t;
//		cout << i;
	}
	cout << ans << endl;
	return 0;
}
