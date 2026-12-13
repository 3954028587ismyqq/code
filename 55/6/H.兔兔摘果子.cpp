#include <iostream>
#include <vector>
using namespace std;


int res;
int t, n, x;
int a[300010];
int fa[300010];
int dep[300010];
int jump(int x) {
	if (x == 0) return 0;
	if (dep[x]) return dep[x];
	return dep[x] = jump(fa[x]) + 1;
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n;
		for (int i = 1; i < n; i++) {
			cin >> fa[i];
			dep[i] = 0;
		}
		res = 0;
		for (int i = 0; i < n; i++) {
			cin >> x;
			if (jump(i) & 1) {
				res ^= x;
			}
		}
		cout << (res ? "win" : "lose") << "\n";
	}
	return 0;
}
/*
1
6
0 0 1 2 4 
8 6 2 6 2 4 
*/
