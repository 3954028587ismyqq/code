#include <iostream>
#include <vector>
#include <deque>
using namespace std;


int n;
char op;
int x, y;
struct p {
	int id;
	p* next;
	p():id(-1), next(nullptr){}
	p(int id):id(id), next(nullptr){}
};
deque<int> q;
int t[1000010];
deque<int> que[1000010];
int main() {
	scanf("%d", &n);
	while (n--) {
		cin >> op;
		if (op == 'A') {
			scanf("%d %d", &x, &y);
			if (t[x] == 0) {
				q.push_back(x);
			}
			que[x].push_front(y);
			t[x]++;
		} else if (op == 'B') {
			if (q.empty()) {
				printf("no one\n");
			} else {
				printf("%d %d\n", q.front(), que[q.front()].front());
				t[q.front()]--;
				que[q.front()].pop_front();
				if (que[q.front()].empty()) {
					q.pop_front();
				}
			}
		}
	}
	return 0;
}
