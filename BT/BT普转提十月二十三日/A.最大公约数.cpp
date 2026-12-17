#include <unordered_map>
#include <algorithm>
#include <iostream>
#include <vector>
#include <array>
using namespace std;


int n;
int a[100010];
vector<int> pr;
bool vis[31622];
int ans[100010];
int min_l[100010];
int min_r[100010];
unordered_map<int, array<int, 100010>> cnt;
void init() {
	for (int i = 2; i <= 31622; i++) {
		if (!vis[i]) {
			pr.push_back(i);
			for (int j = i * i; j <= 31622; j += i) {
				vis[j] = true;
			}
		}
	}
}
int qmi(int x, int p) {
	int res = 1;
	while (p) {
		if (p & 1) res *= x;
		x *= x;
		p >>= 1;
	}
	return res;
}
int main() {
	init();
	cin >> n;
	for (int i = 1; i <= n; i++) {
		ans[i] = 1;
		cin >> a[i];
		for (int p : pr) {
			if (p > a[i] / p) break;
			if (a[i] % p == 0) {
				while (a[i] % p == 0) {
					a[i] /= p;
					cnt[p][i]++;
				}
			}
		}
		if (a[i] > 1) {
			cnt[a[i]][i]++;
			a[i] = 1;
		}
	}
	for (auto&[p, a] : cnt) {
		min_l[0] = 0x3fffffff;
		for (int i = 1; i <= n; i++) {
			min_l[i] = min(a[i], min_l[i - 1]);
		}
		min_r[n + 1] = 0x3fffffff;
		for (int i = n; i >= 1; i--) {
			min_r[i] = min(a[i], min_r[i + 1]);
		}
		for (int i = 1; i <= n; i++) {
			ans[i] *= qmi(p, min(min_l[i - 1], min_r[i + 1]));
		}
	}
	cout << (*max_element(ans + 1, ans + n + 1)) << endl;
	return 0;
}
