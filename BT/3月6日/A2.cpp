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
//		printf("%d: ", i);
		// 集合为空
		if (state.count() == 0) {
			state = e[x][i];
//			printf("No null\t");
//			print(state);
//			printf("\n");
			if (state.count() == 1) {
//				printf("\tOnly X\t");
//				print(state);
//				printf("\n");
				return 1;
			}
			continue;
		}
		// 完全包含了一个更小的集合
		if ((state | e[x][i]) == state && e[x][i].count() < state.count()) {
			state = e[x][i];
//			printf("Shorter·\t");
//			print(state);
//			printf("\n");
			if (state.count() == 1) {
//				printf("\tOnly X\t");
//				print(state);
//				printf("\n");
				return 1;
			}
			continue;
		}
		// 当前状态和当前列只有x相交
		if ((state & e[x][i]).count() == 1) {
//			printf("Only X\t");
//			print(state);
//			printf("\n");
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
//	for (int i = 1; i <= n; i++) {
//		cout << cnt[i] << " ";
//	}
//	cout << endl;
//	cout << func(1);
	for (int x = 1; x <= n; x++) {
		cout << func(x) << " ";
//		printf("\n\n");
	}
	cout << endl;
	return 0;
}
