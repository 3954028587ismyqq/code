#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int n, m;
vector<int> grid;  // 存储网格数据（一维）

// 检查是否存在路径覆盖所有小于val的元素
bool check(int val) {
	int last_col = -1;  // 上一行最右列（初始为-1，表示第一行无限制）
	for (int i = 0; i < n; ++i) {  // 遍历每一行（i从0开始）
		int current_last = -1;    // 当前行最右列（初始为-1，表示无小于val的元素）
		for (int j = 0; j < m; ++j) {  // 遍历每一列（j从0开始）
			int idx = i * m + j;      // 一维索引（i行j列）
			if (grid[idx] < val) {    // 当前元素小于val，需覆盖
				if (j < last_col) {   // 当前列在路径左侧，无法覆盖
					return false;
				}
				current_last = j;     // 更新当前行最右列
			}
		}
		if (current_last != -1) {     // 当前行存在需覆盖元素，更新last_col
			last_col = current_last;
		}
	}
	return true;  // 所有小于val的元素均被覆盖
}

int main() {
	int t;
	cin >> t;
	while (t--) {
		cin >> n >> m;
		grid.resize(n * m);
		for (int i = 0; i < n * m; ++i) {
			cin >> grid[i];
		}
		
		// 二分查找范围：网格元素的最小值到最大值
		int l = *min_element(grid.begin(), grid.end());
		int r = *max_element(grid.begin(), grid.end());
		int ans = l;
		
		// 二分查找最大值val，使得check(val)为true
		while (l <= r) {
			int mid = l + (r - l) / 2;  // 中间值（避免溢出）
			if (check(mid)) {
				ans = mid;  // 记录当前有效val
				l = mid + 1;  // 尝试更大的val
			} else {
				r = mid - 1;  // 尝试更小的val
			}
		}
		cout << ans << endl;
	}
	return 0;
}

