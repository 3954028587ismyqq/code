#include<stdio.h>
#include<cstring>
#include<string.h>
#include<algorithm>
using namespace std;


struct speech {
	int lf, rg;
} sph[100010];

int pal[100010];
int tot, ans, n, m;
char ss[100010], tmp[100010];
bool cmp(const speech &a, const speech &b) {
	if (a.lf == b.lf) return a.rg > b.rg;
	return a.lf < b.lf;
}
void add(int lf, int rg) {
	tot++;
	sph[tot].lf = lf;
	sph[tot].rg = rg;
}
void init() {
	ans = 0, tot = 0, m = 0, n = 0;
	memset(pal, 0, sizeof(pal));
	memset(ss, 0, sizeof(ss));
	memset(tmp, 0, sizeof(tmp));
}
void transfer(char *s) {
	n = strlen(s);
	ss[0] = '+';
	for (int i = 0; i <= n; i++)
		ss[i * 2 + 2] = s[i], ss[i * 2 + 1] = '#';
	ss[2 * n + 2] = '-';
}
void manacher(char *s) {
	int mx = 0, id = 0;
	m = strlen(s + 1); // s+1: 跳过第一个占位字符+
	m--; // 不处理最后一个占位字符-
	for (int i = 1; i <= m; i++) {
		// 利用已知信息减少运算量
		if (mx >= i) pal[i] = min(mx - i + 1, pal[2 * id - i]);
		else pal[i] = 1;
		// 其它地暴力处理
		while (s[i + pal[i]] == s[i - pal[i]])
			pal[i]++;
		// 更新信息以便后面使用
		if (pal[i] + i - 1 > mx)
			mx = pal[i] + i - 1, id = i;
		// 储存每一个回文串
		add(i - pal[i] + 1, i + pal[i] - 1);
	}
}
int main() {
	// 多组输入
	while (scanf("%s", tmp) != EOF) {
		transfer(tmp); // 在字符串中插入#以解决奇偶问题
		manacher(ss); // 匹配回文串
		sort(sph + 1, sph + tot + 1, cmp); // 将回文串排序
		int k = 2, rg = sph[1].rg; // 先选择最长的一段
		while (rg < m) { // 直到区间被完全覆盖
			int now = rg; // 找到连着当前区间的最靠后的区间
			while (k <= tot && sph[k].lf <= rg + 1)
				now = max(now, sph[k].rg), k++;
			// 更新覆盖进度，累加结果
			rg = now, ans++;
		}
		// 输出并清空本组的数据
		printf("%d\n", ans);
		init();
	}
	return 0;
} 


