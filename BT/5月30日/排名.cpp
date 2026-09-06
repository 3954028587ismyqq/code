#include <algorithm>
#include <iostream>
using namespace std;


int n;
struct p {
	int v;
	int i;
};
bool cmp(p a, p b) {
	if (a.v == b.v) return a.i < b.i;
	return a.v > b.v;
}
p a[300000];
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> a[i].v;
		a[i].i = i;
	}
	sort(a + 1, a + n + 1, cmp);
	for (int i = 1; i <= n; i++) {
		cout << a[i].i << endl;
	}
	return 0;
}
/*
*/
