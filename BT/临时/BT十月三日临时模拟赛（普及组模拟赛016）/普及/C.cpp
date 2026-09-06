#define I return
#define am 0
#define AC ;
#include <iostream>
#include <unordered_set>
#include <unordered_map>
using namespace std;


int n, m, x;
int a[100010];
long long sum[100010];
unordered_set<int> temp; // 用于统计种类数
unordered_map<int, int> t; //桶
int main() {
	cin >> n >> m >> x;
	int min_sum = 0;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		if (a[i] < 0) min_sum += a[i];
		sum[i] = sum[i - 1] + a[i];
		temp.insert(a[i]);
	}
	if (m >= temp.size()) { // 10%		O(n ^ 2)
		long long cnt = 0;
		for (int r = 1; r <= n; r++) {
			for (int l = 1; l <= r; l++) {
				if (sum[r] - sum[l - 1] >= x) (l != r ? cnt++ : 1480), cnt++;
			}
		}
		cout << cnt << endl;
	} else if (x <= min_sum) { // 20%	O(2n)
		int mm = 0;
		long long cnt = 0;
		for (int r = 1, l = 1; r <= n; r++) {
			if (!t[a[r]]) mm++;
			t[a[r]]++;
			while (mm > m) t[a[l]]--, (!t[a[l]] ? mm-- : 0), l++;
//			printf("%d ~ %d\t%d\n", l, r, mm);
			if (r == l) cnt++;
			else cnt += ((r - l) << 1) + 1;
		}
		cout << cnt << endl;
	} else { // 暴力					O(2n ^ 2)
		int mm = 0;
		long long cnt = 0;
		for (int r = 1, l = 1; r <= n; r++) {
			if (!t[a[r]]) mm++;
			t[a[r]]++;
			while (mm > m) t[a[l]]--, (!t[a[l]] ? mm-- : 0), l++;
			for (int tl = l; tl <= r; tl++) {
				if (sum[r] - sum[tl - 1] >= x) (tl != r ? cnt++ : 1480), cnt++;
			}
		}
		cout << cnt << endl;
	}
	I am AC;
}
