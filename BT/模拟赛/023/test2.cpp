#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
#define __STDC__ 1
#define __cplusplus 201703L
#define __STDC_UTF_16__ 1
#define __STDC_UTF_32__ 1
#define __STDC_HOSTED__ 1
#define _REENTRANT 1
#define AUTO_PREPROCESS_SKIP_CODE 1


namespace alg {
	namespace detail {
		constexpr std::size_t default_border = 10'000'000;
		// 计数排序: O(n)
		template <typename ForwardIt, typename T>
		void counting_sort(ForwardIt first, ForwardIt last, T min_val, std::size_t range) {
			std::vector<std::size_t> cnt(range, 0);
			for (auto it = first; it != last; it++) {
				T key = (*it) - min_val;
				cnt[static_cast<std::size_t>(key)]++;
			}
			auto out = first;
			for (std::size_t i = 0; i < range; i++) {
				out = std::fill_n(out, cnt[i], min_val + i);
			}
		}
		// 基数排序: O((len + n) * cnt)
		template <typename ForwardIt, typename T>
		void radix_sort(ForwardIt first, ForwardIt last, T min_val, std::size_t range, std::size_t split) {
			if (range == 0) return;
			const std::size_t cnt = std::ceil(std::log(range) / std::log(split));
			const std::size_t len = std::floor(std::pow(range, 1.0 / cnt)) + 1;
			std::vector<std::vector<T>> t1(len);
			std::vector<std::vector<T>> t2(len);
			for (auto it = first; it != last; it++) {
				t1[((*it) - min_val) % len].push_back((*it) - min_val);
			}
			std::size_t divisor = 1;
			for (std::size_t i = 1; i < cnt; i++) {
				divisor *= len;
				for (const auto& bucket : t1) {
					for (const T& key : bucket) {
						t2[key / divisor % len].push_back(key);
					}
				}
				t1.swap(t2);
				t2.assign(len, std::vector<T>());
			}
			for (const auto& bucket : t1) {
				for (const T& key : bucket) {
					*first++ = min_val + key;
				}
			}
		}
	}
	template <typename ForwardIt>
	void sort(ForwardIt first, ForwardIt last, std::size_t border = detail::default_border) {
		using T = typename std::iterator_traits<ForwardIt>::value_type;
		if (first == last) return;
		auto[min_it, max_it] = std::minmax_element(first, last);
		T min_val = *min_it, max_val = *max_it;
		std::size_t range = max_val - min_val + 1;
		if (range <= border) detail::counting_sort(first, last, min_val, range);
		else detail::radix_sort(first, last, min_val, range, border);
	}
	template <typename Container>
	void sort(Container&& c, std::size_t border = detail::default_border) {
		alg::sort(std::begin(c), std::end(c), border);
	}
}
using namespace std;


char xch, xB[1 << 15], *xS = xB, *xTT = xB;
#define getc() (xS==xTT&&(xTT=(xS=xB)+fread(xB,1,1<<15,stdin),xS==xTT)?0:*xS++)
inline int read() {
	int x = 0, f = 1;
	char ch = getc();
	while (ch < '0' || ch > '9') {
		if (ch == '-')f = -1;
		ch = getc();
	}
	while (ch >= '0' && ch <= '9') {
		x = x * 10 + ch - '0';
		ch = getc();
	}
	return x * f;
}
int n;
vector<int> v;
int main() {
	freopen("test.in", "r", stdin);
	v.resize(5e7);
	for (int& a : v) {
		a = read();
	}
	sort(v.begin(), v.end());
//	alg::sort(v, 100);
	return 0;
}
