#include <iostream>
#include <vector>
using namespace std;


int n, l, s, t;
vector<int> e[1010];
int main() {
	cin >> n >> l >> s;
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	double a = 0;
	for (int i = 0; i <= l; i++) {
		for (int j = 0; j <= l; j++) {
			if (i + j >= s) a += 1;
		}
	}
	l++;
	cout << a / l / l << endl;
	return 0;
}
/*
4 2 2
1 2
1 3
1 4
*/
