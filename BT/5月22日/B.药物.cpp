#include <unordered_set>
#include <iostream>
#include <stack>
using namespace std;
using umset = unordered_multiset<int>;

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"


int a[100010];
int n, m, ans;
int l, r, mid;
bool check(int x) {
//	printf("%d: |", x);
	int sum = 0, idx = 1;
	for (int i = 1; i <= n; i++) {
		while (sum < x) {
			if (idx > m) {
//				printf("\b|   %sFalse%s\n", RED, RESET);
				return false;
			}
//			printf("%d ", a[idx]);
			sum += a[idx++];
		}
		sum /= 2;
	}
//	printf("\b|   %sTrue%s\n", GREEN, RESET);
	return true;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		cin >> a[i];
		r = r + a[i];
		l = min(l, a[i]);
	}
	while (l <= r) {
		mid = (l + r) / 2;
		if (check(mid)) {
			ans = max(ans, mid);
			l = mid + 1;
		} else {
			r = mid - 1;
		}
//		cout << l << " " << r << endl;
	}
	cout << ans << endl;
	return 0;
}
/*
6 7
942 6515 9244 10444 11608 15998 18874
*/
