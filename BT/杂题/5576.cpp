#include <algorithm>
#include <iostream>
#include <deque>
using namespace std;


int n, q, t, sum;
int a[1000010];
int h[1000010];
deque<int> v;
int main() {
	cin >> n >> q;
	t = sum = 0;
	for (int i = 1; i <= n; i++) {
		cin >> a[i] >> h[i];
		v.push_back(i);
		sum += h[i];
	}
	sort(v.begin(), v.end());
	while (q--) {
		int f, x;
		cin >> f;
		if (f == 2) {
			cout << sum << endl;
			continue;
		}
		cin >> x;
		t += x;
		while (v.size() && a[v.front()] <= t) {
			sum -= h[v.front()];
			v.pop_front();
		}
	}
	return 0;
}
