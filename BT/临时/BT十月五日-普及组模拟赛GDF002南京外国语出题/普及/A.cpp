#include <unordered_map>
#include <algorithm>
#include <iostream>
using namespace std;


int q, n, top;
int a[100010];
int v[100010];
unordered_map<int, bool> mp;
int main() {
	scanf("%d", &q);
	while (q--) {
		cin >> n;
		top = 0;
		for (int i = 1; i <= n; i++) {
			scanf("%d", a + i);
			if (i >= 2 && a[i] == a[i - 1] && !mp[a[i]]) v[++top] = a[i], mp[a[i]] = 1;
			else if (i >= 3 && a[i] == a[i - 2] && !mp[a[i]]) v[++top] = a[i], mp[a[i]] = 1;
		}
		sort(v + 1, v + top + 1);
		if (top == 0) {
			printf("-1\n");
			continue;
		}
		for (int i = 1; i <= top; i++) printf("%d ", v[i]);
		printf("\n");
		mp.clear();
	}
	return 0;
}
/*
5
5
1 2 2 2 3
6
1 2 3 1 2 3
6
1 1 1 2 2 2
3
3 2 3
2
2 1
*/
