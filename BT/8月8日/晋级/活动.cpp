#include <iostream>
#include <algorithm>
using namespace std;


int n;
int x[200010];
int y[200010];
int z[200010];
int mod[6] {0, 1, 2, 0, 1, 2};
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> x[i] >> y[i] >> z[i];
		if (i == 1)continue;
		x[i] += max(y[i - 1], z[i - 1]);
		y[i] += max(x[i - 1], z[i - 1]);
		z[i] += max(y[i - 1], x[i - 1]);
	}
	cout << max({x[n], y[n], z[n]}) << endl;
	return 0;
}
