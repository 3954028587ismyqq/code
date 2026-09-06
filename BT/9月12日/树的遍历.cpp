#include <unordered_map>
#include <iostream>
using namespace std;


int dep = 0;
string a, b; // a:前序遍历	b:中序遍历
unordered_map<char, int> ch; // ch[i]:字符i所在的位置
void dfs(int l, int r) { // 中序遍历上的范围
	if (dep >= 10) return;
	printf("%s%d ~ %d\n", string(dep, '\t').c_str(), l, r);
	if (l == r) { // 叶子节点
		cout << b[l];
		return;
	}
	dep++;
	if (ch[a[l]] > l) dfs(l, ch[a[l]] - 1); // 如果有左孩子
	if (ch[a[l]] < r) dfs(ch[a[l]] + 1, r); // 如果有右孩子
	dep--;
	cout << a[l]; // 后序遍历
}
int main() {
	cin >> a >> b;
	for (size_t i = 0; i < b.size(); i++) { // 初始化
		ch[b[i]] = i;
	}
	dfs(0, b.size() - 1); // 执行
	return 0;
}
/*
ABD
DBA
*/
