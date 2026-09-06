#include <algorithm>
#include <iostream>
#include <queue>
using namespace std;


int a[100010];
long long temp, sum;
int n, m, x, k;
priority_queue<int> q, p;
int main() { // O((m + n) log n)
	scanf("%d %d %d %d", &n, &m, &x, &k);
	for (int i = 1; i <= n; i++) scanf("%d", a + i);
	sort(a + 1, a + n + 1); // k + x - 1后面的不要 O(n log n)
	for (int i = 1; i <= k - 1; i++) { // O(n log n)
		p.push(a[i]); // 进入预备堆
	}
	sum = 0;
	for (int i = k; i <= k + x - 1; i++) { // O(n log n)
		q.push(a[i]); // 进入正式堆
		sum += a[i]; // 累加和
	}
	printf("%lld\n", sum);
	while (m--) { // O(m log n)
		scanf("%lld", &temp);
		p.push(temp);
		q.push(p.top());
		sum = sum + p.top() - q.top();
		p.pop();
		q.pop();
		printf("%lld\n", sum);
	}
	return 0;
}
