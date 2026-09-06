#include <iostream>
#include <random>
//#include <cstring>
//#include <deque>
using namespace std;


int n, m;
//long long ans;
int w[1010][1010];
string maze[1010];
//bool vis[1010][1010][2];
//unsigned long long ret = 0;
//inline unsigned long long pow(unsigned long long x, unsigned long long y) {
//	unsigned long long sum = 1;
//	while (y--) sum *= x;
//	return sum;
//}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) cin >> maze[i], maze[i] = " " + maze[i];
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			cin >> w[i][j];
		}
	}
	random_device rd;
	uniform_int_distribution<unsigned long long> rand((unsigned long long)1 << 50, (unsigned long long)1 << 63 << 1);
	cout << rand(rd) << endl;
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= m; j++) {
////			printf("\n");
//			memset(vis, 0, sizeof(vis));
//			int x = i, y = j;
//			bool foot = 0;
//			long long sum = w[i][j];
//			w[i][j] = -w[i][j];
//			ans = INT64_MIN;
//			while (!vis[x][y][foot]) {
////				printf("(%d, %d) sum:%lld foot:%d", x, y, sum, foot);
//				vis[x][y][foot] = true;
//				switch (maze[x][y]) {
//					case '^':
//						x--;
//						break;
//					case 'v':
//						x++;
//						break;
//					case '<':
//						y--;
//						break;
//					case '>':
//						y++;
//						break;
//				}
//				if (x < 1 || x > n || y < 1 || y > n) break;
//				if (vis[x][y][!foot]) {
//					break;
//				}
//				if (foot == 0) {
//					sum -= w[x][y];
//				} else {
//					sum += w[x][y];
//					w[x][y] = -w[x][y];
//				}
//				foot = !foot;
//				ans = max(ans, sum);
////				printf(" ans:%lld\n", ans);
//			}
//			ret += (ans + 1e15) * pow(2e15, (i - 1) * m + j - 1);
//		}
//	}
//	cout << ret << endl;
	return 0;
}
