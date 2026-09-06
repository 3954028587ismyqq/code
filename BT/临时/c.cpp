#include <unordered_map>
#include <iostream>
using namespace std;
#define f(i, j) ((i << 3) | j)



int n, k;
unordered_map<long long, int> minn_; // 第i个往后2^j位的最大值
unordered_map<long long, int> maxx_; // 第i个往后2^j位的最小值
struct p_ {
	size_t i;
	bool is_max;
	int& operator[](size_t j) {
		return (is_max ? maxx_[f(i, j)] : minn_[f(i, j)]);
	}
};
struct p {
	bool is_max;
	p_&& operator[](size_t i) {
		return p_{i, is_max};
	}
} maxx, minn;
int logg[100010];
bool cheak(int l, int r) { // 判断区间是否可行O(1)
	int lg = logg[r - l + 1]; // 计算长度log值
	int a = max(maxx[l][lg], maxx[r - (1 << lg) + 1][lg]); // 以l开头的区间与以r结尾的区间的最大值
	int b = min(minn[l][lg], minn[r - (1 << lg) + 1][lg]); // 以l开头的区间与以r结尾的区间的最小值
	return abs(a - b) >= k; // 如果时间差足够吃完所有
}
int main() { // 总时间复杂度:O(n log n)
	cin >> n >> k;
	logg[0] = -1;
	for (int i = 1; i <= n; i++) {
		cin >> minn[i][0]; // 输入Venn的作业
		logg[i] = logg[i >> 1] + 1; // 根据性质预先计算log值
	}
	for (int i = 1; i <= n; i++) {
		cin >> maxx[i][0]; // 输入BLUESKY007的作业
	}
	for (int j = 1; (1 << j) <= n; j++) { // 计算ST表O(n log n)
		for (int i = 1; i + (1 << j) - 1 <= n; i++) {
			minn[i][j] = min(minn[i][j - 1], minn[i + (1 << (j - 1))][j - 1]); // 分为两个部分计算
			maxx[i][j] = max(maxx[i][j - 1], maxx[i + (1 << (j - 1))][j - 1]);
		}
	}
	int l, r, ans = 0x3fffffff;
	l = r = 1;
	while (r < n || l < r) { // 移动窗口O(n)
		if (cheak(l, r)) { // 如果是可行的方案
//			printf("%d ~ %d\n", l, r);
			ans = min(ans, r - l + 1); // 计算ans
			l++; // 尝试更小的区间
		} else {
			if (r == n) break; // 如果到头就退出
			r++; // 向右扩展更多数字
		}
	}
	if (ans == 0x3fffffff) { // 如果都不行
		cout << "So Sad!" << endl; // 输出So Sad!
	} else {
		cout << ans << endl; // 输出ans
	}
	return 0;
}
