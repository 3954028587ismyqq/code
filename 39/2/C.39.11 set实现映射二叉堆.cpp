#include <unordered_map>
#include <iostream>
#include <set>
using namespace std;


int n;
int op, id;
unordered_map<int, int> val;
template<typename T>
struct cmp : public binary_function<T, T, bool>{
	constexpr bool operator()
	(const T& __x, const T& __y) const
	{ return val[__x] < val[__y]; }
};
set<int, cmp<int>> s;
int main() {
	cin >> n;
	for (int i = 1; i <= n; i++) {
		cin >> op;
		if (op == 1) {
			cin >> id;
			cin >> val[id];
			s.insert(id);
		} else if (op == 2) {
			cout << *s.begin() << " " << val[*s.begin()] << endl;
			s.erase(s.begin());
		} else {
			cin >> id;
			cin >> val[id];
			s.erase(s.find(id));
			s.insert(id);
		}
	}
	return 0;
}
