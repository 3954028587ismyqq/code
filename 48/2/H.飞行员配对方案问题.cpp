#include <iostream>
#include <cstring>
#include <vector>
using namespace std;


int cnt;
int a, b;
int n, m;
bool st[210];
int match[210];
bool g[210][210];
vector<int> e[210];
bool find(int x, int dep) {
//	printf("\033[32m%sFind: %d\n\033[0m", string(dep, '\t').c_str(), x);
	for (int i : e[x]) {
		if (!st[i]) {
			st[i] = 1;
			if (match[i] == 0 || find(match[i], dep + 1)) {
				match[i] = x;
//				printf("\033[34m%sE[x]: ", string(dep + 1, '\t').c_str());
//				for (int v : e[x]) {
//					if (v == i) printf("\033[33m");
//					printf("%d \033[34m", v);
//				}
//				printf("\n\033[0m");
				return true;
			}
		}
	}
	return false;
}
int main() {
	cin >> n >> m;
	while (cin >> a >> b, a != -1) {
		e[a].push_back(b);
	}
	cnt = 0;
	for (int i = 1; i <= n; i++) {
		memset(st, 0, sizeof(st));
		if (find(i, 0)) cnt++;
	}
	cout << cnt << endl;
	return 0;
}
/*
7 21
1 8
1 9
1 10
1 11
1 12
1 14
3 8
3 10
3 12
3 13
5 10
7 8
7 9
7 11
-1 -1
*/
