#include <bits/stdc++.h>
#define int long long //将int定义为Long Long,防止溢出
#define endl '\n'
using namespace std;
using i64 = long long; //另一种tong Long别名

// 地图最大尺寸
// 无穷大值
// n行,m列,c个幽灵(题目中的t)
//st[0/1][x][y]:在奇偶性0/1时,(x,y)是否有幽灵
// 距离数组 d[t][rs][x][y]
int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1}; //四个方向
int n, m, c;
const int N = 1010;
const int inf = 2e18;
int d[2][2][1010][1010];
int st[2][1010][1010];
signed main() {
	cin >> n >> m >> c;
	// 读入幽灵信总
	for (int i = 1; i <= c; i ++ ) {
		int x, y;
		cin >> x >> y;
		st[0][x][y] = st[1][x][y] = 1;
	}

	// 初始化距高数組为无穷大
	for (int i = 1; i <= n; i ++ ) {
		for (int j = 1; j <= m; j ++ ) {
			for (int k = 0; k < 2; k ++ ) {
				for (int l = 0; l < 2; l++ ) { //rs 时停剩余
					d[k][l][i][j] = inf;
				}
			}
		}
	}
	// 初始状态:起点(1,1),奇偶性t=1,有时停(rs=1),距离0
	d[1][1][1][1] = 0;
	// 优先队列(小根堆),元素为{距离,x,y, tyrs}
	priority_queue<array<int, 5>, vector<array<int, 5>>, greater<array<int, 5>>> heap;
	heap.push({0, 1, 1, 1, 1});
	while (heap.size()) {
		//取出当前距离最小的状态
		auto [dis, x, y, t, rs] = heap.top();
		heap.pop();

		//如果到达终点,输出答案(由于Dijkstra性质,第一次取出终点即为最短时间)
		if (x == n && y == m) {
			cout << dis << endl;
			return 0;
		}

		// 尝试正常移动:四个方向
		for (int i = 0; i < 4; i ++ ) {
			int a = x + dx[i], b = y + dy[i];
			if (a <= 0 || a > n || b <= 0 || b > m) {
				continue; //越界
			}
			//检查移动后位置在新奇偶性下是否有幽灵
			// 移动花费1秒,奇偶性变为t^1
			if (!st[t ^ 1][a][b] && d[t][rs][x][y] + 1 < d[t ^ 1][rs][a][b]) {
				d[t ^ 1][rs][a][b] = d[t][rs][x][y] + 1;
				heap.push({d[t ^ 1][rs][a][b], a, b, t ^ 1, rs});

				//如果还可以使用时停,尝试使用时停连续移动两步
				if (rs) {
					for (int j = 0; j < 4; j ++ ) {
						int c = a + dx[j], e = b + dy[j]; // 第二步日标位置
						if (c <= 0 || c > n || e <= 0 || e > m) {
							continue; // 越界
						}
						//使用时停:连续移动两步,总时间+2
						//幽灵在时停期问静止,位置由t^1决定
						//需要两步位置在t^1下都没有幽灵
						if ((!st[t ^ 1][a][b]) && (!st[t ^ 1][c][e]) && d[t][rs][x][y] + 2 < d[t][0][c][e]) {
							d[t][0][c][e] = d[t][rs][x][y] + 2;
							heap.push({d[t][0][c][e], c, e, t, 0}); // rsXe
						}
					}
				}
			}
		}
	}
	// 队列为空仍未到达终点,说明不可达
	cout << "-1\n";
	return 0;
}
