#include <bits/stdc++.h>
using namespace std;


int n, mmax;
int c[100010];
int d[100010];
int num[100010];
inline int lowbit(int x) {
	return x & (-x);
}
inline int getsum(int x) { //区间求和
	int res = 0;
	while (x) {
		res += c[x];
		x -= lowbit(x);
	}
	return res;
}
inline void update(int x, int v) { //插入数值
	while (x <= mmax) {
		c[x] += v;
		x += lowbit(x);
	}
}
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; ++ i) {
		int ty; //算法和Y轴基本没有关系，所以随便找个变量储存Y轴坐标就行了
		scanf("%d%d", &num[i], &ty);
		++ num[i]; //可能会出现x = 0的情况，所以集体向右移1格
		mmax = max(num[i], mmax); //找到最大的x，当作边界条件
	}
	for (int i = 1; i <= n; ++ i) {
		++ d[getsum(num[i])]; //getsum求出当前节点的等级
		update(num[i], 1); //将当前节点插入树状数组
	}
	for (int i = 0; i < n; ++ i)
		printf("%d\n", d[i]);
	return 0;
}
