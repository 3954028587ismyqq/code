#include <deque>
#include <iostream>
#include <concepts>
using namespace std;


enum class op {
	Add, Sub, Mul, Div, Mod
};
template <typename T>
struct _op {
	op op;
	T val;
};
template <typename T>
class value {
	public:
		T _val;
		deque<_op<T>> step;
		value() = default;
		value(T val):_val(val) {}
		value(const value<T>& other):_val(other._val), step(other.step) {}
		void calculate() {
			while (step.size()) {
				switch (step.front().op) {
					case op::Add:
						_val += step.front().val;
					case op::Sub:
						_val -= step.front().val;
					case op::Mul:
						_val *= step.front().val;
					case op::Div:
						_val /= step.front().val;
					case op::Mod:
						_val %= step.front().val;
				}printf("%d,%d   ", step.front().val, _val);
				step.pop_front();
			}
			cout << endl;
		}
		template<typename U>
		value operator+(U b) const {
			value ret{_val, step};
			ret.step.push_back({op::Add, b});
			return ret;
		}
		template<typename U>
		value operator-(U b) const {
			value ret{_val, step};
			ret.step.push_back({op::Sub, b});
			return ret;
		}
		template<typename U>
		value operator*(U b) const {
			value ret{_val, step};
			ret.step.push_back({op::Mul, b});
			return ret;
		}
		template<typename U>
		value operator/(U b) const {
			value ret{_val, step};
			ret.step.push_back({op::Div, b});
			return ret;
		}
		template<typename U>
		value operator%(U b) const {
			value ret{_val, step};
			ret.step.push_back({op::Mod, b});
			return ret;
		}
		
		template<convertible_to<T> U>
		void operator+=(U b) {
			step.push_back({op::Add, b});
		}
		template<convertible_to<T> U>
		void operator-=(U b) {
			step.push_back({op::Sub, b});
		}
		template<convertible_to<T> U>
		void operator*=(U b) {
			step.push_back({op::Mul, b});
		}
		template<convertible_to<T> U>
		void operator/=(U b) {
			step.push_back({op::Div, b});
		}
		template<convertible_to<T> U>
		void operator%=(U b) {
			step.push_back({op::Mod, b});
		}
		template<convertible_to<T> U>
		U operator=(U b) {
			step.clear();
			_val = b;
			return b;
		}
		
		template <convertible_to<T> U>
		operator U() const {
			value<T> temp(*this);
			temp.calculate();
			return temp._val;
		}
};
int main() {
	value<int> a{78};
	a += 100;
	cout << a._val << endl;
	a *= 10;
	cout << a._val << endl;
	a.calculate();
	cout << a._val << endl;
	a -= 10000;
	cout << a._val << endl;
	a = 10;
	cout << a._val << endl;
	return 0;
}
