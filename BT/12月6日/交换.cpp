#include <bits/stdc++.h>
using namespace std;

int n, m;
int a[10][10], b[10][10];
int c[10][10];

int main() {
	// 输入矩阵的行数和列数
	scanf("%d%d", &n, &m);
	
	// 输入矩阵a并将其复制到矩阵c
	for(int i = 0; i < n; i++) {
		for(int j = 0; j < m; j++) {
			scanf("%d", &a[i][j]);
			c[i][j] = a[i][j];
		}
	}
	
	// 输入矩阵b
	for(int i = 0; i < n; i++) {
		for(int j = 0; j < m; j++) {
			scanf("%d", &b[i][j]);
		}
	}
	
	int ans = INT_MAX; // 使用INT_MAX表示无穷大
	vector<int> v(n); // 行的全排列
	for(int i = 0; i < n; i++) {
		v[i] = i;
	}
	
	do {
		int now = 0; // 当前行的逆序对
		for(int i = 0; i < n; i++) {
			for(int j = 0; j < m; j++) {
				c[v[i]][j] = a[i][j];
			}
		}
		
		for(int i = 0; i < n; i++) {
			for(int j = i - 1; j >= 0; j--) {
				now += v[j] > v[i]; // 计算行的逆序对
			}
		}
		
		vector<int> w(m); // 列的全排列
		for(int i = 0; i < m; i++) {
			w[i] = i;
		}
		
		int tmp = INT_MAX;
		
		do {
			bool sol = true; // 是否满足条件
			for(int i = 0; i < n; i++) {
				for(int j = 0; j < m; j++) {
					if(c[i][w[j]] != b[i][j]) { // 判断是否与b匹配
						sol = false;
						break;
					}
				}
				if (!sol) break;
			}
			
			if(sol) {
				int ts = 0; // 当前列的逆序对
				for(int i = 0; i < m; i++) {
					for(int j = i - 1; j >= 0; j--) {
						ts += w[j] > w[i]; // 计算列的逆序对
					}
				}
				tmp = min(tmp, ts); // 更新列逆序对的最小值
			}
		} while(next_permutation(w.begin(), w.end())); // 列全排列
		
		if(tmp < INT_MAX) {
			ans = min(ans, now + tmp); // 更新最终答案
		}
	} while(next_permutation(v.begin(), v.end())); // 行全排列
	if(ans==INT_MAX) {
		ans = -1; // 无解
	}
	printf("%d\n", ans); // 输出结果
	return 0;
}
