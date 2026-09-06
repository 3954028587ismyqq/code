#include <iostream>
#include <vector>
using namespace std;
vector<int> G[105];
int fa[105], in[105], out[105];
int n, m, f, cntout, cntin;
void init() {
	for (int i = 1; i <= n; i++) {
		fa[i] = i;
	}
}
int get(int x) {
	if (fa[x] == x) {
		return x;
	}
	return fa[x] = get(fa[x]);
}
void merge(int x, int y) {
	x = get(x);
	y = get(y);
	if (x != y) {
		fa[y] = x;
		f--;
	}
}

int main() {
	cin >> n >> m;
	init();
	f = n;
	for (int i = 0; i < m; i++) {
		int u, v;
		cin >> u >> v;
		G[u].push_back(v);
		merge(u, v);
		in[v]++;
		out[u]++;
	}
	if (f != 1) {
		cout << "No" << endl;
		return 0;
	}
	for (int i = 1; i <= n; i++) {
		if (in[i] - out[i] == 1) {
//			cout << "#########" << i << endl;
			cntin++;
			if (cntin > 1) {
				cout << "No";
				return 0;
			}
		} else if (out[i] - in[i] == 1) {
//			cout << "#########" << i << endl;
			cntout++;
			if (cntout > 1) {
				cout << "No";
				return 0;
			}
		} else if (in[i] != out[i]) {
//			cout <<"######" << i << endl;
			cout << "No";
			return 0;
		}
	}
	if (cntin + cntout == 0) {
		cout << "Euler loop";
	} else if (cntin + cntout == 2) {
		cout << "Euler path";
	} else {
//		cout <<"######" << cntin << " " << cntout << endl;
		cout << "No";
	}
	return 0;
}
