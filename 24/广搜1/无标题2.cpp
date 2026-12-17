#include<bits/stdc++.h>
using namespace std;
char Map[105][105];
int n, m, l[8][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}};
int vis[105][105];
struct mmp {
	int x, y, step;
} f, v;
queue <mmp> q;
void printmm() {
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			printf("%2d ",vis[i][j]);
		}
		cout << endl;
	}
}
int bfs() {
	int tot = 0;
	f.step = 0;
	q.push(f);
	while (!q.empty()) {
		f = q.front();
		q.pop();
		tot = max(tot, f.step);
		for (int i = 0; i < 8; i++) {
			v.x = f.x + l[i][0];
			v.y = f.y + l[i][1];
			v.step = f.step + 1;
			if (v.x < 1 || v.x > n || v.y < 1 || v.y > m) continue;
			if (vis[v.x][v.y]) continue;
			if (Map[v.x][v.y] == '*') continue;
			q.push(v);
			vis[v.x][v.y] = v.step;
		}
		cout << "\n--------------\n";
		printmm();
		cout << "\n--------------\n";
	}
	return tot;
}
int main() {
	freopen("test.in","r",stdin);
	// 快速读入和输出，适用于大数据（数据>5w）时候
	ios_base::sync_with_stdio(0);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);

	cin >> m >> n >> f.y >> f.x;
	f.x = n + 1 - f.x;
	vis[f.x][f.y] = 1;
	for (int i = 1; i <= n; i++){
//	for (int i = n; i > 0; i--){
		for (int j = 1; j <= m; j++){
			cin >> Map[i][j];
			//		vis[i][j] = 99;
		}
	}
	cout << bfs() << endl;
	return 0;
}
/*
1 2 3 4 5 6 7 8 9 
9 8 7 6 5 4 3 2 1
*/
