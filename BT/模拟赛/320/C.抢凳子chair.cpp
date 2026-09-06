#include <iostream>
using namespace std;


int n, m;
int a[500010];
int b[500010];
bool no1, no3;
// id[i]: 第i个凳子上的人
// sc[i]: 编号为i的人的分数
// pos[i]: 编号为i的人所在的凳子
// lpos[i]: 编号为i的人在本次移动前所在位置
// die[i]: 编号为i的人是否已死亡
int id[3010];
int pos[3010];
int lpos[3010];
int sc[500010];
bool die[3010];
void DebugOutput(int x, int y) {
	printf("\033[31m-------------------------\033[0m\n");
	printf("\033[32m%d %d\n", x, y);
	// 下标
	cout << "      ";
	for (int i = 0; i <= n; i++) cout << i << " ";
	cout << endl;
	// lpos
	cout << "lpos: - ";
	for (int i = 1; i <= n; i++) {
		if (die[i]) cout << "- ";
		else cout << lpos[i] << " ";
	}
	cout << endl;
	// pos
	cout << " pos: - ";
	for (int i = 1; i <= n; i++) {
		if (die[i]) cout << "- ";
		else cout << pos[i] << " ";
	}
	cout << endl;
	// id
	cout << "  id: ";
	for (int i = 0; i < n; i++) {
		if (die[id[i]]) cout << "- ";
		else cout << id[i] << " ";
	}
	cout << "-\n";
	// sc
	cout << "  sc: - ";
	for (int i = 1; i <= n; i++) {
		if (die[i]) cout << "- ";
		else cout << sc[i] << " ";
	}
	cout << endl;
}
int main() {
	cin >> n >> m;
	die[0] = no1 = no3 = true;
	for (int i = 1; i <= m; i++) {
		cin >> a[i] >> b[i];
		if (a[i] == 1) no1 = false;
		if (a[i] == 3) no3 = false;
	}
	if (no1) {
		for (int i = 1; i <= n; i++) {
			cout << 0 << " ";
		}
		cout << endl;
		return 0;
	} else if (no3) {
		int move = 1;
		for (int i = 1; i <= m; i++) {
			if (a[i] == 1) sc[(b[i] - move + n) % n]++;
			else if (a[i] == 2) move += b[i];
		}
		for (int i = 1; i <= n; i++) {
			cout << sc[i] << " ";
		}
		cout << endl;
		return 0;
	}
	// init
	for (int i = 1; i <= n; i++) {
		pos[i] = i % n;
		id[pos[i]] = i;
	}
	for (int i = 1; i <= m; i++) {
		if (a[i] == 1) {
			sc[id[b[i] % n]]++;
		} else if (a[i] == 2) {
			for (int j = 0; j < n; j++) id[j] = 0;
			for (int j = 1; j <= n; j++) {
				if (!die[j]) {
					pos[j] = (pos[j] + b[i]) % n;
					id[pos[j]] = j;
				}
			}
		} else if (a[i] == 3) {
			swap(lpos, pos);
			for (int j = 0; j < n; j++) id[j] = 0;
			for (int j = 1; j <= n; j++) {
				if (!die[j]) {
					pos[j] = (pos[j] * b[i]) % n;
					if (id[pos[j]]) {
						if (abs(lpos[id[pos[j]]] - pos[j]) > abs(lpos[j] - pos[j])) {
							die[id[pos[j]]] = true;
							id[pos[j]] = j;
						} else die[j] = true;
					} else {
						id[pos[j]] = j;
					}
				}
			}
		}
//		DebugOutput(a[i], b[i]);
	}
//	printf("\033[31m-------------------------\033[0m\n");
	for (int i = 1; i <= n; i++) {
		cout << sc[i] << " ";
	}
	cout << endl;
	return 0;
}
