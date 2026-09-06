#include <iostream>
#include <algorithm>
using namespace std;


int ans;
struct Item {
	int c, w;
};
Item item[1010];
bool cmp(Item a, Item b) {
	return a.c * b.w < a.w * b.c;
}
int main() {
	int n, v;
	cin >> n >> v;
	for (int i = 1; i <= n; i++) {
		cin >> item[i].w >> item[i].c;
	}
	sort(item + 1, item + n + 1, cmp);
	for (int i = 1; i <= n; i++) {
		ans += item[i].w * min(v, item[i].c) / item[i].c;
		v -= min(v, item[i].c);
	}
	cout << ans << endl;
	return 0;
}

