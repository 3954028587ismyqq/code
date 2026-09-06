#include<iostream>
#include <algorithm>
#include <queue>
using namespace std;


struct node {
	int a, b;
} job[200010];

int cmp(node job, node b) {
	return job.a > b.a;
}
priority_queue<int> q;
int n, m, ans;
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> job[i].a >> job[i].b;
	}
	sort(job + 1, job + n + 1, cmp);
	int cnt = 1;
	for (int i = 1; i <= m; i++) {
		while (job[cnt].a <= i && cnt <= n) {
			q.push(job[cnt].b);
			cnt++;
		}
		if (!q.empty()) {
			ans += q.top();
			q.pop();
		}
	}
	cout << ans << endl;
	return 0;
}
