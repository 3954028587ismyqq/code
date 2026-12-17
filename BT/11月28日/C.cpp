#include <iostream>
#include <algorithm>
using namespace std;


long long sum = 0;
long long n, d, bot;
long long a[1000010];
int main() {
	cin >> n >> d;
	for (int i = 1; i <= n; i++) cin >> a[i];
	sort(a + 1, a + n + 1);
	bot = 1;
	for (int i = 1; i <= n; i++) {
		while (a[bot] + d < a[i]) bot++;
		sum += i - bot;
	}
	cout << sum << endl;
	return 0;
}
