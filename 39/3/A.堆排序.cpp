#include <iostream>
#include <vector>
using namespace std;


template<typename T>
class heap {
	protected:
		vector<T> a{0};
	public:
		heap() = default;
		heap(const vector<T>& other) {
			for (const T && it : other) {
				push(it);
			}
		}
		void push(const T& x) {
			a.push_back(x);
			size_t p = a.size() - 1;
			while (p > 1) {
				if (a[p] < a[p >> 1]) {
					swap(a[p], a[p >> 1]);
				}
				p >>= 1;
			}
		}
		size_t size() {
			return a.size() - 1;
		}
		bool empty() {
			return a.size() == 1;
		}
		T top() {
			return a[1];
		}
		T pop() {
			T ret = a[1];
			swap(a[1], a[a.size() - 1]);
			a.pop_back();
			
			size_t p = 1;
			while ((p << 1) < a.size()) {
				size_t minChild = p << 1;
				if ((p << 1) + 1 < a.size() && a[(p << 1) + 1] < a[minChild]) {
					minChild = (p << 1) + 1;
				}
				if (a[p] > a[minChild]) {
					swap(a[p], a[minChild]);
					p = minChild;
				} else {
					break;
				}
			}
			return ret;
		}
		void print() {
			for (int it : a) {
				cout << it << " ";
			}
			cout << endl;
		}
};

int n, m;
heap<int> h;
int main() {
	cin >> n >> m;
	for (int t, i = 1; i <= n; i++) {
		cin >> t;
		h.push(t);
//		h.print();
	}
//	cout << endl;
	for (int i = 1; i <= m; i++) {
		cout << h.pop() << " ";
//		cout << "\t";
//		h.print();
	}
	return 0;
}


