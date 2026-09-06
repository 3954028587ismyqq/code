#include<iostream>
#include<queue>
#include<map>
#include<string>
using namespace std;

string s;
int xx[4] = {0, 0, 1, -1};
int yy[4] = {1, -1, 0, 0};
const string sg = "123804765"; //目标状态
struct num {
	string ss;
	int step;
};
map<string, bool> mp;
queue<num> q;
int a[5][5], k;
bool check(int x, int y) {
	if (x < 1 || x > 3 || y < 1 || y > 3) return false;
	return true;
}
int main() {
	cin >> s;
	if (s == sg) {
		cout << 0;
		return 0;

	}
	q.push((num) {
		s, 0
	});
	while (!q.empty()) {
		num f = q.front();
		q.pop();
		int x, y;
		k = -1;
		for (int i = 1; i < 4; i++) {
			for (int j = 1; j < 4; j++) {
				a[i][j] = f.ss[++k] - '0'; //将字符串分解为九宫格
				if (a[i][j] == 0) { //定位‘0’的位置
					x = i;
					y = j;
				}
			}
		}
		for (int i = 0; i < 4; i++) { //可操作步奏
			int nx = x + xx[i];
			int ny = y + yy[i];
			if (check(nx, ny)) {
				swap(a[x][y], a[nx][ny]);
				string ss;
				for (int ii = 1; ii < 4; ii++) {
					for (int jj = 1; jj < 4; jj++) {
						ss = ss + (char)(a[ii][jj] + '0'); //交换位置后将产生新的字符
					}
				}
				if (!mp[ss]) { //查询
					if (ss == sg) {
						cout << f.step + 1;
						return 0;
					}
					mp[ss] = true; //注意标记该状态已出现过
					q.push((num) {
						ss, f.step + 1
					});
				}
			}
			swap(a[x][y], a[nx][ny]);
		}
	}
}
