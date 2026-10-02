#include <iostream>
#include <stack>
using namespace std;


int ans;
int s1, s2;
int t, n, m;
int a[35][35];
stack<int> st;
stack<int> st2;
void dfs(const int& i, const int& j) {
	s1 += a[i][j];
	st.push(a[i][j]);
	if (i == n && j == m) {
		while (st.size()) {
			st2.push(st.top());
			s2 += (s1 - (n + m - 1) * st.top()) * (s1 - (n + m - 1) * st.top());
//			cout << (s1 - (n + m - 1) * st.top()) * (s1 - (n + m - 1) * st.top()) << endl;
			st.pop();
		}
		ans = min(ans, s2 / (n + m - 1));
		while (st2.size()) {
			st.push(st2.top());
			st2.pop(); 
		}
//		cout << endl << endl;
	}
	if (i != n) dfs(i + 1, j);
	if (j != m) dfs(i, j + 1);
	s1 -= a[i][j];
	st.pop();
}
int main() {
	cin >> t;
	while (t--) {
		cin >> n >> m;
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= m; j++) {
				cin >> a[i][j];
			}
		}
		ans = 0x3fffffff;
		dfs(1, 1);
		cout << ans << endl;
	}
	return 0;
}
