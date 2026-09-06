#include <iostream>
#include <algorithm> 
using namespace std;


int n, m;
int fa[40010];
struct node {
	int x, y, v;
}a[100010];

bool cmp(node x, node y) {
	return x.v > y.v;
}

int find(int x) {
	if (fa[x] == x) {
		return x;
	}
	return fa[x] = find(fa[x]);
}
void merge(int x, int y) {
	int fx = find(x), fy = find(y);
	if (fx != fy) {
		fa[fy] = fx;
	}
}	

int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> a[i].x >> a[i].y >> a[i].v;
	}
	sort(a + 1, a + m + 1, cmp);
	for (int i = 1; i <= n * 2; i++) {
		fa[i] = i;
	}
	for (int i = 1; i <= m; i++) {
		if (find(a[i].x) == find(a[i].y)) {
			cout << a[i].v; //如果矛盾，则输出此时的怨气值
			return 0;
		}
		merge(a[i].x + n, a[i].y); //合并x的假想敌和y
		merge(a[i].x, a[i].y + n); //合并x和y的假想敌
	}
	cout << 0 << endl;
	return 0;
}

