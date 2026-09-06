#include <queue>
#include <deque>
#include <iostream>
#include <algorithm>
using namespace std;


int n;
queue<int> q;
struct node {
	int in; 
	int d;
} f[100010];
deque <int > e[100010];
int main() {
	scanf("%d", &n);
	for (int i = 1; i < n; i ++) {
		int u, v;
		scanf("%d%d", &u, &v);
		f[u].in++;
		f[v].in++;
		e[u].push_back(v);
		e[v].push_back(u);   
	}
	for (int i = 1; i <= n; i ++) {
		if (f[i].in == 1) {
			q.push(i);
			f[i].in = 0; 
			f[i].d = 1; 
		}
	}
	while (q.size()) {
		int x = q.front();
		q.pop();
		for (int i = 0; i < e[x].size(); i++) {
			int y = e[x][i];
			f[y].in--;
			if (f[y].in == 1) { 
				q.push(y);
				f[y].d = f[x].d + 1;
			}
		}
	}
	for (int i = 1; i <= n; i ++) {
		printf("%d\n", f[i].d);
	}
	return 0;
}

