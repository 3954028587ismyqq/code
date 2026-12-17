
#include<bits/stdc++.h>
using namespace std;

struct node {
	string s;  // 当前数字串
	int yu;    // 当前余数
};

queue<node> q;
bool done[10005];  // 余数标记数组
int n;

void bfs(int x) {
	if (x == 1) { // 特判x=1的情况
		cout << "1\n";
		return;
	}
	memset(done, 0, sizeof(done));
	while (!q.empty()) q.pop();

	node tmp;
	tmp.s = "1";
	tmp.yu = 1 % x;
	done[tmp.yu] = 1;
	q.push(tmp);

	while (!q.empty()) {
		node t = q.front();
		q.pop();
		for (int i = 0; i <= 1; i++) {
			node t2;
			t2.yu = (t.yu * 10 + i) % x;
			t2.s = t.s + char('0' + i);
			if (t2.yu == 0) {
				cout << t2.s << endl;
				return;
			}
			if (!done[t2.yu]) {
				done[t2.yu] = 1;
				q.push(t2);
			}
		}
	}
}

int main() {
	cin >> n;
	while (n--) {
		int x;
		cin >> x;
		bfs(x);
	}
	return 0;
}

