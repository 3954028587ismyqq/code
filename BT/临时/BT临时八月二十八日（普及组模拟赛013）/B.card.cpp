#include <unordered_map>
#include <iostream>
using namespace std;


int n, k;
string a[15];
long long sum = 0;
unordered_map<string, bool> mp;
int main() {
	cin >> n >> k;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	if (k == 1) {
		for (int i = 1; i <= n; i++) {
			if (!mp[a[i]]) {
				mp[a[i]] = 1;
				sum++;
			}
		}
		cout << sum << endl;
	} else if (k == 2) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (j == i) continue;
				if (!mp[a[i] + a[j]]) {
					mp[a[i] + a[j]] = 1;
					sum++;
				}
			}
		}
		cout << sum << endl;
	} else if (k == 3) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (j == i) continue;
				for (int k = 1; k <= n; k++) {
					if (k == j || k == i) continue;
					if (!mp[a[i] + a[j] + a[k]]) {
						mp[a[i] + a[j] + a[k]] = 1;
						sum++;
					}
				}
			}
		}
		cout << sum << endl;
	} else if (k == 4) {
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				if (j == i) continue;
				for (int k = 1; k <= n; k++) {
					if (k == i || k == j) continue;
					for (int x = 1; x <= n; x++) {
						if (x == i || x == j || x == k) continue;
						if (!mp[a[i] + a[j] + a[k] + a[x]]) {
							mp[a[i] + a[j] + a[k] + a[x]] = 1;
							sum++;
						}
					}
				}
			}
		}
		cout << sum << endl;
	} else {
		while (true); // 永远不会被执行
	}
	return 0;
}
/*
6 1
72 2 12 7 2 1
*/
