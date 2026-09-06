#include <iostream>
using namespace std;

const int maxn = 110;

int a[maxn];
int minv[maxn << 2];
void build(int id, int l, int r) {
	if (l == r) {
		minv[id] = a[l];
		return;
	}
	int mid = (l + r) >> 1;
	build(id << 1, l, mid);
	build(id << 1 | 1, mid + 1, r);
	minv[id] = min(minv[id << 1], minv[id << 1 | 1]);
}
int main() {
	int n;
	string a, b;
	cin >> a;
	cout << a;
	return 0;
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
	}
	build(1, 1, n);
	return 0;
}

