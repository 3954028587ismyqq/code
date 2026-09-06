#include <algorithm>
#include <iostream>
#include <cstring>
using namespace std;


int n, k, ans;
int a[4001];
char s[4001];
int main() {
	scanf("%d %d %s", &n, &k, s + 1); // 读入
	for (int i = 1; i <= n; i++) { // 假设以i为中心向外扩
		memset(a, 0, sizeof(a)); // 初始化代价数组
		int tot = 0, totl = 0, totr = 0;
		for (int j = i - 1; j >= 1; j--) { // 向左扫描
			if (s[i] == s[j]) { // 可能的字符
				a[++tot] = i - j - 1 - totl; // 转移的代价
				++totl; //可能的字符数，用于计算代价
			}
		}
		for (int j = i + 1; j <= n; j++) { // 向右扫描
			if (s[i] == s[j]) { // 可能的字符
				a[++tot] = j - i - 1 - totr; // 代价
				++totr; // 字符数
			}
		}
		int kk = k; // 还能交换多少次
		int sum = 1; // 换来了多少个
		sort(a + 1, a + 1 + tot); // 将代价从小带大排序
		while ((sum <= tot) && (a[sum] <= kk)) { // 还有的合并且还能合并
			kk -= a[sum++]; // 合并并计数
		}
		// 统计最大值
		ans = max(ans, sum);
	}
	// 输出
	printf("%d", ans);
	return 0;
}
