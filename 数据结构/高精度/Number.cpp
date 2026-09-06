#include "Auto_preprocess.h"
#include <iostream>
#include <vector>
using namespace std;


namespace alg {
	class big_int {
	protected:
		bool neg = false;
		// 小端存储
		vector<uint32_t> d;
		static constexpr uint32_t BASE = 1000000000u;
	public:
		big_int() = default;
		big_int(big_int&&) = default;
		big_int(const big_int& o): neg(o.neg), d(o.d) {}
		template<typename T>
		big_int(T o) {
			if (o < 0) {
				neg = 1;
				o = -o;
			}
			while (o) {
				d.emplace_back(o % BASE);
				o /= BASE;
			}
		}
		big_int& operator=(big_int&&) = default;
		big_int& operator=(const big_int&) = default;
		big_int abs() const {
			big_int r = *this;
			r.neg = false;
			return r;
		}
		bool operator<(const big_int& o) const {
			if (neg != o.neg) return neg > o.neg;
			if (d.size() != o.d.size()) return neg ^ (d.size() < o.d.size());
			for (int i = d.size() - 1; i >= 0; i--) {
				if (d[i] != o.d[i]) return neg ^ (d[i] < o.d[i]);
			}
			return false;
		}
		bool operator>(const big_int& o) const {
			if (neg != o.neg) return neg < o.neg;
			if (d.size() != o.d.size()) return neg ^ (d.size() > o.d.size());
			for (int i = d.size() - 1; i >= 0; i--) {
				if (d[i] != o.d[i]) return neg ^ (d[i] > o.d[i]);
			}
			return false;
		}
		bool operator==(const big_int& o) const {
			return !((*this) < o) && !((*this) > o);
		}
		bool operator!=(const big_int& o) const {
			return ((*this) < o) || ((*this) > o);
		}
		bool operator<=(const big_int& o) const {
			return !((*this) > o);
		}
		bool operator>=(const big_int& o) const {
			return !((*this) < o);
		}
		big_int operator+() const {
			return (*this);
		}
		big_int operator-() const {
			big_int result{*this};
			result.neg = !result.neg;
			return result;
		}
		big_int operator+(const big_int& o) const {
			big_int result, t;
			if (neg == o.neg) {
				result = (*this);
				for (size_t i = 0; i < max(result.d.size(), o.d.size()); i++) {
					if (i >= result.d.size()) {
						result.d.emplace_back(o.d[i]);
					} else if (i < o.d.size()) {
						result.d[i] += o.d[i];
					}
					if (result.d[i] >= BASE) {
						if (i + 1 < result.d.size()) result.d[i + 1]++;
						else result.d.emplace_back(1);
						result.d[i] -= BASE;
					}
				}
			} else {
				result = o;
				t = (*this);
				if (result < t) swap(result, t);
				if (t.abs() <= result.abs()) result.neg = 0;
				else result.neg = 1, swap(result.d, t.d);
				for (size_t i = 0; i < result.d.size(); i++) { // abs(result) >= abs(t)
					if (i < t.d.size()) {
						result.d[i] -= t.d[i];
					}
					if (result.d[i] < 0) {
						result.d[i - 1]++;
						result.d[i] += BASE;
					}
				}
				while (!result.d.back()) {
					result.d.pop_back();
				}
			}
			return result;
		}
		big_int operator-(const big_int& o) const {
			return *this + (-o);
		}
		big_int& operator+=(const big_int& o) {
			return *this = (*this) + o;
		}
		big_int& operator-=(const big_int& o) {
			return *this = (*this) - o;
		}
	};
}
namespace std {
	inline alg::big_int abs(const alg::big_int& x) {
		return x.abs();
	}
}
