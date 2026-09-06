#include <iostream>
#include <vector>
#include <set>
using namespace std;

int main() {
	int n;
	cin >> n;
	multiset<int> s;
	vector<int> ops; // 用于记录所有插入操作，方便后续按插入顺序删除或修改
	for (int i = 0; i < n; i++) {
		string op;
		cin >> op;
		if (op == "I") {
			int x;
			cin >> x;
			s.insert(x);
			ops.push_back(x);
		} else if (op == "PM") {
//			cout << "\033[32m";
			if (s.empty()) cout << 0 << endl;
			else cout << *s.begin() << endl;
//			cout << "\033[0m";
		} else if (op == "DM") {
			if (s.empty()) cout << "#####################################" << endl;
			else s.erase(s.begin());
		} else if (op == "D") {
			int k;
			cin >> k;
			if (s.find(ops[k - 1]) != s.end()) {
				s.erase(s.find(ops[k - 1]));
			}
		} else if (op == "C") {
			int k, x;
			cin >> k >> x;
			if (s.find(ops[k - 1]) != s.end()) {
				s.erase(s.find(ops[k - 1]));
				s.insert(x);
			}
			ops[k - 1] = x;
		}
	}
	return 0;
}

