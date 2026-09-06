#include <iostream>
using namespace std;


int f[100000], re[100000];
int n, m, a, b, p, ans = 0;
int find(int a) {
	int fa = f[a];
	if (a != fa) {
		f[a] = find(fa);
		re[a] = (re[a] + re[fa]) % 3;
		return f[a];
	} else return fa;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) f[i] = i, re[i] = 0;
	for (int i = 1; i <= m; i++) {
		cin >> p >> a >> b;
		if ((a > n || b > n) || (p == 2 && a == b)) { //两种特殊情况
			ans++;
			continue;
		}
		if (p == 1) { //对关系1讨论
			int f1 = find(a), f2 = find(b);
			if (f1 == f2 && re[a] != re[b]) { //判断是否在同一棵树及两者是否为同种动物。
				ans++;
				continue;
			} else if (f1 != f2) {
				f[f1] = f2;
				re[f1] = (3 - re[a] + re[b]) % 3; //合并
			}
		}
		if (p == 2) { //对关系2讨论
			int f1 = find(a), f2 = find(b);
			if (f1 == f2) {
				int rela = (re[a] - re[b] + 3) % 3; //用两个节点与父亲的关系推出两者关系

				if (rela != 1) {
					//					cout<<"HERE?"<<endl;
					ans++;
					continue;
				}
			} else {
				int f1 = find(a), f2 = find(b);
				f[f1] = f2;
				re[f1] = (3 - re[a] + re[b] + 1) % 3; //合并
			}
		}
	}
	cout << ans << endl;
	return 0;
}

