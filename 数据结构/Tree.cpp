#include <iostream>
#include <vector>
using namespace std;


namespace alg {
	template<typename T>
	class tree {
	protected:
		size_t siz;
		vector<tree*> ch;
	public:
		T data;
		tree():siz{1}, ch{} {}
		tree(T data) : siz{1}, ch{}, data{data} {}
		void insert(tree& tr) {
			ch.push_back(&tr);
			siz += tr.siz;
		}
		void insert(tree&& tr) {
			ch.push_back(new tree(tr));
			siz += tr.siz;
		}
		void insert(const T& data) {
			ch.push_back(new tree(data));
			siz++;
		}
		size_t size() {
			return siz;
		}
		vector<tree*>::iterator begin() {
			return ch.begin();
		}
		vector<tree*>::iterator end() {
			return ch.end();
		}
		void clear() {
			siz = 1;
			data = T{};
			ch.clear();
		}
	};
}
int main() {
	alg::tree<int> t;
	return 0;
}
