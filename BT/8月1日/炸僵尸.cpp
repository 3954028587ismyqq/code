#include <iostream>
using namespace std;


int n, m, sx, sy, ans = 0;
string maze[2500];
bool vis[2500][2500];
template <typename T>
class my_queue {
	private:
		T val[2500 * 2500];
		int l = 1, r = 0;
	public:
		my_queue() {}
		inline size_t size() {
			return r - l + 1;
		}
		inline bool empty() {
			return r - l + 1 == 0;
		}
		inline void push(const T& v) {
			val[++r] = v;
		}
		inline void push(const T& v1, const T& v2) {
			val[++r] = v1;
			val[++r] = v2;
		}
		inline void pop() {
			l++;
		}
		inline T front() {
			return val[l];
		}
};
int dx[] {1, -1, 0, 0};
int dy[] {0, 0, 1, -1};
my_queue<int> q;
inline int update(const int& x, const int& y) {
	// 先计数可以打到的僵尸
	bool w, a, s, d;
	w = s = a = d = 1;
	int wcnt, scnt, acnt, dcnt, i;
	wcnt = scnt = acnt = dcnt = 0;
	i = 0;
	while (y - i > 0 && w) {
		w = maze[x][y - i] != '#'; // 左
		if (w && maze[x][y - i] == 'G') wcnt++;
		i++;
	}
	i = 0;
	while (y + i < m + 1 && s) {
		s = maze[x][y + i] != '#'; // 右
		if (s && maze[x][y + i] == 'G') scnt++;
		i++;
	}
	i = 0;
	while (x - i > 0 && a) {
		a = maze[x - i][y] != '#'; // 上
		if (a && maze[x - i][y] == 'G') acnt++;
		i++;
	}
	i = 0;
	while (x + i < n + 1 && d) {
		d = maze[x + i][y] != '#'; // 下
		if (d && maze[x + i][y] == 'G') dcnt++;
		i++;
	}
	return wcnt + scnt + acnt + dcnt;
}
int main() {
	cin >> n >> m >> sx >> sy;
	for (int i = 1; i <= n; i++) {
		cin >> maze[i];
		maze[i] = " " + maze[i];
	}
	q.push(sx, sy);
	vis[sx][sy] = 1;
	while (q.size()) {
		int x, y;
		x = q.front();
		q.pop();
		y = q.front();
		q.pop();
		ans = max(ans, update(x, y));

		for (int i = 0; i < 4; i++) {
			int tx = x + dx[i];
			int ty = y + dy[i];
			if (maze[tx][ty] == '.' && !vis[tx][ty]) {
				q.push(tx, ty);
				vis[tx][ty] = 1;
			}
		}
	}
	cout << ans << endl;
	return 0;
}
