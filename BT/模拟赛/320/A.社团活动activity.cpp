#include <algorithm>
#include <iostream>
using namespace std;


int a[50010];
int id[50010];
int n, m, l, r, k;
unsigned long long sum;
inline bool cmp(const int& i, const int& j) {
	return a[i] < a[j];
}
int main() {
	scanf("%d%d", &n, &m);
	for (int i = 1; i <= n; i++) {
		scanf("%d", a + i);
		id[i] = i;
	}
	while (m--) {
		scanf("%d%d", &l, &r);
//		printf("\033[31m");
		// l + (r - l) / 2再向上取整
		k = (r + l + 1) / 2;
		sort(id + l, id + r + 1, cmp);
		sum = 0, k = a[id[k]];
//		cout << "k:" << k << endl;
//		cout << "id:";
//		for (int i = l; i <= r; i++) cout << id[i] << " ";
//		cout << endl;
		for (int i = l; i <= r; i++) {
			sum += abs(a[i] - k);
			id[i] = i;
		}
		printf("%lld\n", sum);
//		printf("\033[0m");
	}
	return 0;
}
