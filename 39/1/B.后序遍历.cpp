#include <iostream>
#include <algorithm>
using namespace std;


string a, b;
void dfs(int x, int y, int p, int q) {
	if (x > y || p > q) return;
	int i = b.find(a[x]);
	dfs(x + 1, x + i - p, p, i - 1);
	dfs(x + i - p + 1, y, i + 1, q);
	cout << a[x];
}
int main() {
	cin >> b >> a;
	dfs(0, a.size() - 1, 0, b.size() - 1);
	return 0;
}
