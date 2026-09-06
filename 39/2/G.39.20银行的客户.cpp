#include <unordered_map>
#include <iostream>
#include <queue>
#include <set>
using namespace std;


int op;
int x, w;
queue<int> ans;
set<int> minn, maxx;
unordered_map<int, int> id;
int main() {
	
	while (scanf("%d", &op)) {
		if (op == 1) {
			scanf("%d%d", &x, &w);
			id[w] = x;
			minn.insert(w);
			maxx.insert(-w);
		} else if (op != 0 && minn.empty()) {
			printf("0\n");
		} else if (op == 2) {
			printf("%d\n", id[-*maxx.begin()]);
			minn.erase(minn.find(-*maxx.begin()));
			maxx.erase(maxx.begin());
		} else if (op == 3) {
			printf("%d\n", id[*minn.begin()]);
			maxx.erase(maxx.find(-*minn.begin()));
			minn.erase(minn.begin());
		} else {
			break;
		}
	}
	return 0;
}
