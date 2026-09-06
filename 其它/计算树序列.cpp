#include <iostream>
using std::cin, std::cout, std::endl;


int n;
char ch;
bool flag; // 1为前序
struct p{
	int l, r;
	p() = default;
	p(int _l, int _r): l(_l), r(_r) {}
} node[1005];
int a[1005], b[1005], c[1005];
void dfs(int begin, int end) {
	int x = (flag == 1 ? a[begin++] : a[end--]);
	if (begin > end) {
		node[x] = {0, 0};
		return;
	}
	if (c[x] == begin) { // 只有右子树
		int l, r;
		l = c[x] + 1;
		r = end;
		node[x] = (flag == 1 ? p{0, l} : p{0, r});
	} else if (c[x] == end) { // 只有左子树
		int l, r;
		l = begin;
		r = c[x] - 1;
		node[x] = (flag == 1 ? p{l, 0} : p{r, 0});
	} else { // 都有
		int l1, l2, r1, r2;
		l1 = begin;
		r1 = c[x] - 1;
		l2 = c[x] + 1;
		r2 = end;
		node[x] = (flag == 1 ? p{a[l1], a[l2]} : p{a[r1], a[r2]});
		dfs(l1, r1);
		dfs(l2, r2);
	}
}
void print(int root) {
	if (root) {
//		cout << char(root) << " " << char(node[root].l) << endl;
//		cout << char(root) << " " << char(node[root].r) << endl;
		if (flag) {
			print(node[root].l);
			print(node[root].r);
			cout << char(root);
		} else {
			cout << char(root);
			print(node[root].l);
			print(node[root].r);
		}
	}
}
int main() {
	cin >> n >> flag;
	for (int i = 1; i <= n; i++) {
		cin >> ch;
		a[i] = ch;
	}
	for (int i = 1; i <= n; i++) {
		cin >> ch;
		b[i] = ch;
		c[b[i]] = i;
	}
	dfs(1, n);
	print(flag ? a[1] : a[n]);
	return 0;
}
/*
7 1
ABDEFCG
DEBACFG
DEBCGFA

*/
