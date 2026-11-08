#include <iostream>
#include <vector>
#include <queue>

using namespace std;

const int MOD = 1000000007;


long long power(long long base, long long exp) {
	long long res = 1;
	base %= MOD;
	while (exp > 0) {
		if (exp % 2 == 1) res = (res * base) % MOD;
		base = (base * base) % MOD;
		exp /= 2;
	}
	return res;
}

int main() {
	
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	int N, K;
	if (!(cin >> N >> K)) return 0;
	
	vector<int> f(N + 1);
	vector<int> indegree(N + 1, 0);
	
	for (int i = 1; i <= N; ++i) {
		cin >> f[i];
		indegree[f[i]]++;
	}
	
	
	queue<int> q;
	for (int i = 1; i <= N; ++i) {
		if (indegree[i] == 0) {
			q.push(i);
		}
	}
	
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		int v = f[u];
		indegree[v]--;
		if (indegree[v] == 0) {
			q.push(v);
		}
	}
	
	long long total_ways = 1;
	long long total_cycle_nodes = 0;
	
	
	for (int i = 1; i <= N; ++i) {
		if (indegree[i] > 0) {
			int len = 0;
			int curr = i;
			
			while (indegree[curr] > 0) {
				indegree[curr] = 0;
				curr = f[curr];
				len++;
			}
			
			total_cycle_nodes += len;
			long long ways = 0;
			
			if (len == 1) {
				
				ways = K % MOD;
			} else {
				
				long long p = power(K - 1, len);
				if (len % 2 == 1) {
					ways = (p - (K - 1) % MOD + MOD) % MOD;
				} else {
					ways = (p + (K - 1) % MOD) % MOD;
				}
			}
			total_ways = (total_ways * ways) % MOD;
		}
	}
	
	
	long long tree_nodes = N - total_cycle_nodes;
	long long tree_ways = power(K - 1, tree_nodes);
	
	long long ans = (total_ways * tree_ways) % MOD;
	cout << ans << "\n";
	
	return 0;
}
