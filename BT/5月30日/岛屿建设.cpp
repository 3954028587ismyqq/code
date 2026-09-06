#include <iostream>
using namespace std;


int n, m, cnt = 0, ret = 0;
string maze[1010];
bool f(int a, int b) {
	return maze[a][b] == '.';
}
bool cheak(int a, int b) {
	return f(a, b) && f(a - 1, b) && f(a, b - 1) && f(a + 1, b) && f(a, b + 1);
}
bool cheak2(int a, int b) {
	return cheak(a, b) + cheak(a - 1, b) + cheak(a, b - 1)
			+ cheak(a + 1, b) + cheak(a, b + 1);
}
int main() {
	cin >> n >> m;
	string t = "";
	for (int i = 0; i <= m + 5; i++) {
		t += ".";
	}
	for (int i = 0; i <= n + 5; i++) {
		maze[i] = t;
	}
	for(int i = 1; i <= n; i++) {
		string t;
		cin >> t;
		for (int j = 1; j <= n; j++) {
			maze[i][j] = t[j];
		}
	}
	for(int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (cheak(i, j)) {
				cnt++; 
			}
		}
	}
	for(int i = 1; i <= n; i++) {
		for (int j = 1; j <= n; j++) {
			if (maze[i][j] == '#') {
				ret = max(ret, cnt + cheak2(i, j));
			}
		}
	}
	cout << ret << endl;
	return 0;
}
