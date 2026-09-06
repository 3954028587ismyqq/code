#include <iostream>
#include <vector>
#include <cmath>
using namespace std;
using ll = long long;


ll n, p;
ll qmi(ll a, ll b, ll mod) {
	ll res = 1 % mod;
	a %= mod;
	while (b) {
		if (b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}
vector<int> primes;
vector<bool> is_composite;
void init(int max_val) {
	is_composite.resize(max_val + 1, false);
	for (int i = 2; i <= max_val; ++i) {
		if (!is_composite[i]) {
			primes.push_back(i);
		}
		for (size_t j = 0; j < primes.size() && i * primes[j] <= max_val; ++j) {
			is_composite[i * primes[j]] = true;
			if (i % primes[j] == 0) break;
		}
	}
}
ll get_exp(ll n, ll prime) {
	ll count = 0;
	while (n) {
		n /= prime;
		count += n;
	}
	return count;
}
int main() {
	cin >> n >> p;
	init(2 * n);
	ll ans = 1;
	for (int prime : primes) {
		ll exp_val = get_exp(2 * n, prime) - get_exp(n + 1, prime) - get_exp(n, prime);
		ans = ans * qmi(prime, exp_val, p) % p;
	}
	cout << ans << endl;
	return 0;
}

