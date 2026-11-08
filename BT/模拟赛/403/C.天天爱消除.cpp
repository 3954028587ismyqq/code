#include <bits/stdc++.h> // 万能头
#define inf 0x3f3f3f3f // 无穷大
using namespace std; // 命名空间
// 空行
// 空行
int fx[] = {1, -1, 0, 0}; // 四个方向上x轴的偏移
int fy[] = {0, 0, 1, -1}; // 四个方向上y轴的偏移
// 长，宽，颜色，所属连通块，当前最优值，访问标记
int n, m, col[7][7], id[7][7], ans = inf, vis[7][7];
bool checkclear() { // 检查是否被清空
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (col[i][j])return 0;
		}
	}
	return 1;
}
void number(int x, int y, int num) { // 填充整个联通块为num
	vis[x][y] = 1;
	id[x][y] = num;
	for (int i = 0; i < 4; i++) {
		int nx = x + fx[i], ny = y + fy[i];
		if (col[nx][ny] == col[x][y] && !vis[nx][ny]) {
			number(nx, ny, num);
		}
	}
}
int getnum() { // 标记所有连通块并计数
	int cnt = 0;
	memset(vis, 0, sizeof(vis));
	memset(id, 0, sizeof(id));
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (col[i][j] && !vis[i][j]) {
				number(i, j, ++cnt);
			}
		}
	}
	return cnt;
}
void clearup(int num) { // 清空一个连通块
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (id[i][j] == num) {
				col[i][j] = 0;
			}
		}
	}
}
void movedown() { // 整体向下移
	for (int j = 1; j <= m; j++) { // 每一列
		int cnt = n;
		for (int i = n; i; i--) { // 向下压缩
			if (col[i][j]) {
				col[cnt--][j] = col[i][j];
			}
		}
		for (int i = cnt; i; i--) { // 将原位置上的清空
			col[i][j] = 0;
		}
	}
}
void moveleft() { // 向左压缩
	int cnt = 1;
	for (int j = 1; j <= m; j++) { // 每一列
		bool flag = 0;
		for (int i = 1; i <= n; i++) {
			if (col[i][j]) {
				flag = 1;
				break;
			}
		}
		if (flag) { // 此列不空
			for (int i = 1; i <= n; i++) { // 移动至空位
				col[i][cnt] = col[i][j];
			}
			cnt++;
		}
	}
	for (int j = cnt; j <= m; j++) { // 清除空位
		for (int i = 1; i <= n; i++) {
			col[i][j] = 0;
		}
	}
}
void dfs(int dep) { // dep:删了几次
	if (dep >= ans)return ; // 最优性剪枝: 继续不可能更优
	if (checkclear()) { // 结束了？
		ans = min(ans, dep); // 更新答案
		return ;
	}
	int sz = getnum(); // 分块
	int tmp[7][7], tmpid[7][7]; // 暂存数据，便于以后恢复
	memcpy(tmp, col, sizeof(tmp));
	memcpy(tmpid, id, sizeof(tmpid));
	for (int i = 1; i <= sz; i++) {
		clearup(i); // 删除连通块i
		movedown(); // 向下掉落
		moveleft(); // 向左合并
		dfs(dep + 1); // 下一步
		memcpy(col, tmp, sizeof(tmp)); // 恢复数据至这一步执行前
		memcpy(id, tmpid, sizeof(tmpid));
	}
}
int main() {
	scanf("%d%d", &n, &m); // 输入
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> col[i][j];
		}
	}
	dfs(0); // 开始消除
	cout << ans << endl; // 输出结果
	return 0;
}
