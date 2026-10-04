#include <iostream>
#include <vector>
using namespace std;

const long long mod = 1'000'000'007;


int n;
int p[100010];
long long w[100010];
vector<int> e[100010];
long long sum[100010];
void dfs(const int& u) {
	sum[u] = w[u] % mod;
	for (const int& v : e[u]) {
		dfs(v);
		sum[u] = (sum[u] + sum[v]) % mod; 
	}
}
int main() {
	cin >> n >> w[1];
	w[1] %= mod;
	for (int i = 2; i <= n; i++) {
		cin >> p[i] >> w[i];
		w[i] %= mod;
		e[p[i]].push_back(i);
	}
	dfs(1);
	long long ans = 0;
	for (int i = 1; i <= n; i++) {
		long long ps = 0;
		for (const int& j : e[i]) {
			ps = (ps + sum[j] * sum[j] % mod) % mod;
		}
		ans = (ans + (sum[i] * sum[i] % mod - ps + mod) % mod * w[i]) % mod;
	}
	cout << ans << endl;
	return 0;
}
