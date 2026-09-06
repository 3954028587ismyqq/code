#include <bits/stdc++.h>
using namespace std;


const int N = 500100;

int n, a[N];
int sum[2 * N], s[N]; 
struct node {
	int x, y, z;
} ans[N];
bool comp2(node p, node q) {
	if (p.z < q.z) return 0;
	if (p.z > q.z) return 1;
	if (p.y - p.x < q.y - q.x) return 1;
	if (p.y - p.x > q.y - q.x) return 0;
	if (p.x < q.x) return 1;
	return 0;
}
struct node2 {
	int k, c, ss;
} num[N];
bool comp(node2 p, node2 q) {
	if (p.c < q.c) return 1;
	return 0;
}
int main() {
	scanf("%d", &n);
	for (int i = 1; i <= n; i++) {
		scanf("%d", &a[i]);
		if (a[i] == i) s[i] = s[i - 1] + 1; 
		else s[i] = s[i - 1];
		num[i].k = i;
		num[i].c = abs(i - a[i]) / 2; 
		num[i].ss = a[i];
	}
	sort(num + 1, num + n + 1, comp); 
	for (int i = 1; i <= n; i++) {
		int mx = max(num[i].k, num[i].ss), mn = min(num[i].k, num[i].ss); 
		if ((mx - mn) % 2 == 0) { 
			int tmp = mn + (mx - mn) / 2;
			sum[tmp]++;
			ans[i].x = mn;
			ans[i].y = mx;
			ans[i].z = sum[tmp] - (s[mx] - s[mn - 1]);
		} else {
			int tmp = mn + n + (mx - mn) / 2; 
			sum[tmp]++;
			ans[i].x = mn;
			ans[i].y = mx;
			ans[i].z = sum[tmp] - (s[mx] - s[mn - 1]);
		}
		
	}
	sort(ans + 1, ans + n + 1, comp2);
	printf("%d %d\n", a[ans[1].x], a[ans[1].y]);
	return 0;
}

