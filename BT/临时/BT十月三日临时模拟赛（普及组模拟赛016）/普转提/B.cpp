#include <iostream>
using namespace std;


int n, m;
int a[100010];
pair<int, int> t[100010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= m; i++) {
		int a, b, c;
		cin >> a >> b >> c;
		t[a] = {b, c};
		t[b] = {a, c};
	}
	return 0;
}
