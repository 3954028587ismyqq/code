#include <algorithm>
#include <iostream>
using namespace std;


int n, m;
int k, x;
int y[500010];
int id[500010];
pair<int, int> a[500010];
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> x >> y[i];
		a[i] = {x, i};
		id[i] = i;
	}
	sort(id + 1, id + n + 1, [&](int i, int j) {
		return a[i] < a[j];
	});
	k = id - unique(id + 1, id + n + 1, [&](int i, int j) {
		return a[i] == a[j];
	});
	for (int i = 1; i <= n; i++) {

	}
	return 0;
}
