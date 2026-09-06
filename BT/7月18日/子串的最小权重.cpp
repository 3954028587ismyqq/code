#include <iostream>
using namespace std;


string s;
int t, n, q, z, cnt, ans;
int main() {
	cin >> t;
	while (t--) {
		cin >> s;
		n = s.size();
		s = " " + s; // 使字符串索引从1开始
		for (int i = 1; i <= n; i++) {
			if (s[i] == '1') cnt++; // 统计1
		}
		int lp, rp;
		lp = rp = 1; // 都从1开始
		q = z = 0; // 0个的大小都是0
		ans = cnt; // 空串等于外面1的数量
		while (1) {
			while (rp < n && z <= q + cnt) { // 里面的0比外面的1少才循环, 否则不然不如当前答案
				if (s[rp] == '0') {
					z++; // 里面进入一个0
				} else {
					cnt--; // 外面少一个1
				}
				rp++; // 右移
				ans = min(ans, max(z, q + cnt)); // 更新值
			}
			while (lp < rp && q + cnt <= z) { // 里面的1比外面的0少才循环, 否则不然不如当前答案
				if (s[lp] == '0') {
					z--; // 里面少一个0
				} else {
					q++; // 外面多一个1
				}
				lp++; // 右移
				ans = min(ans, max(z, q + cnt)); // 更新值
			}
			if (rp == n) break; // 到头了
		}
		cout << ans << endl;
	}
}
