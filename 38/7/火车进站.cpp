#include <iostream>
#include <algorithm>
using namespace std;


int n, m;
int dp1[110];
int dp2[110][110];
int dp3[110][110][110];
struct p {
	int l, r;
} s[110];
bool cmp(p a, p b) {
	if (a.l == b.l) {
		return a.r < b.r;
	}
	return a.l < b.l;
}
int main() {
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		cin >> s[i].l >> s[i].r;
	}
	sort(s + 1, s + n + 1, cmp);
	int ans = min(n, m);
	if (m == 1) {
		for (int i = 1; i <= n; i++) {
			dp1[i] = 1;
		}
		for (int i = 2; i <= n; i++) {
			for (int j = 1; j < i; j++) {
				if (s[j].r <= s[i].l) {
					dp1[i] = max(dp1[i], dp1[j] + 1);
				}
			}
			ans = max(ans, dp1[i]);
		}
	} else if (m == 2){
		for (int i = 1; i <= n; i++) {
			for (int j = i + 1; j <= n; j++) {
				if (s[i].r > s[j].r) continue;
				dp2[i][j] = 2;
				for (int k = 1; k < i; k++) {
					if (s[k].r <= s[j].l) {
						dp2[i][j] = max(dp2[i][j], dp2[k][j] + 1);
					}
				}
				ans = max(ans, dp2[i][j]);
			}
		}
	} else {
		for (int i = 1; i <= n; i++) {
			for (int j = i + 1; j <= n; j++) {
				for (int k = j + 1; k <= n; k++) {
					if (s[i].r > s[j].r || s[j].r > s[k].r) continue;
					dp3[i][j][k] = 3;
					for (int l = 1; l < i; l++) {
						if (s[l].r <= s[k].l) {
							dp3[i][j][k] = max(dp3[i][j][k], dp3[l][i][j] + 1);
						}
					}
					ans = max(ans, dp3[i][j][k]);
				}
			}
		}
	}
	cout << ans << endl;
	return 0;
}
