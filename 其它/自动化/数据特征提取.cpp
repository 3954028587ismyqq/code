/*
3月6日, 普转提A.感

标程O(2^m*n^2)
我的O(mn), 整整少了100万倍的计算量
可以多处理500倍的数据

思路:
	可以证明对于任意多个互不重复的状态
	最多只需要查询状态的两个变量
	即可确定唯一一个状态
*/
#include <iostream>
#include <bitset>
using namespace std;


int n, m;
int cnt[25];
int a[25][25];
bitset<25> e[25][25];
void print(const bitset<25>& bit) {
	for (int i = 1; i <= m; i++) {
		cout << bit[i];
	}
}
int func(int x) {
	if (cnt[x] != m) {
		return 1;
	}
	bitset<25> state;
	for (int i = 1; i <= m; i++) {
		// 集合为空
		if (state.count() == 0) {
			state = e[x][i];
			if (state.count() == 1) {
				return 1;
			}
			continue;
		}
		// 完全包含了一个更小的集合
		if ((state | e[x][i]) == state && e[x][i].count() < state.count()) {
			state = e[x][i];
			if (state.count() == 1) {
				return 1;
			}
			continue;
		}
		// 当前状态和当前列只有x相交
		if ((state & e[x][i]).count() == 1) {
			return 2;
		}
	}
	return -1;
}
int main() {
	cin >> n >> m;
	for (int x = 1; x <= n; x++) {
		for (int i = 1; i <= m; i++) {
			cin >> a[x][i];
		}
	}
	for (int i = 1; i <= m; i++) {
		for (int x = 1; x <= n; x++) {
			for (int y = 1; y <= n; y++) {
				if (a[x][i] == a[y][i]) {
					e[x][i][y] = true;
				}
			}
			if (e[x][i].count() > 1) {
				cnt[x]++;
			}
		}
	}
	for (int x = 1; x <= n; x++) {
		cout << func(x) << " ";
	}
	cout << endl;
	return 0;
}
