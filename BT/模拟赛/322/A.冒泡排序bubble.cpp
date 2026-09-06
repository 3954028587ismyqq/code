#include <bits/stdc++.h>
int n, k, a[1000010], id[1000010];
int main() {
	scanf("%d%d", &n, &k);
	for (int i = 1; (id[i] = i) <= n; i++) scanf("%d", a + i);
	std::stable_sort(id + 1, id + n + 1, [](int i, int j) {
		return (i % k == j % k) ? a[i] < a[j] : 0;});
	for (int i = 1; i <= n; i++) printf("%d ", a[id[i]]);
	return 0;
}
