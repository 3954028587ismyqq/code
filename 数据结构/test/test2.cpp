#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <set>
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
		void counting_sort(ForwardIt first, const ForwardIt& last, const T& min_val, const std::size_t& range) {
			std::vector<std::size_t> cnt(range, 0);
			for (auto it = first; it != last; it++) {
				cnt[(*it) - min_val]++;
			}
			for (std::size_t i = 0; i < range; i++) {
				first = std::fill_n(first, cnt[i], min_val + i);
			}
		}
		// 基数排序: O(n + sqrt(max))
		template <typename ForwardIt, typename T>
		void radix_sort(ForwardIt first, const ForwardIt& last, const T& min_val, const std::size_t& range) {
			const std::size_t len = std::floor(std::sqrt(range)) + 1;
			std::vector<std::vector<T>> t1(len);
			std::vector<std::vector<T>> t2(len);
			for (auto it = first; it != last; it++) {
				t1[((*it) - min_val) % len].push_back((*it) - min_val);
			}
			for (const auto& bucket : t1) {
				for (const T& key : bucket) {
					t2[key / len].push_back(key);
				}
			}
			for (const auto& bucket : t2) {
				for (const T& key : bucket) {
					*first++ = min_val + key;
				}
			}
		}
	}
	template <typename ForwardIt>
	void sort(const ForwardIt& first, const ForwardIt& last, std::size_t border = detail::default_border) {
		using T = typename std::iterator_traits<ForwardIt>::value_type;
		if (first == last) return;
		auto[min_it, max_it] = std::minmax_element(first, last);
		T min_val = *min_it, max_val = *max_it;
		std::size_t range = max_val - min_val + 1;
		if (range <= border) detail::counting_sort(first, last, min_val, range);
		else detail::radix_sort(first, last, min_val, range);
	}
	template <typename Container>
	void sort(Container&& c, std::size_t border = detail::default_border) {
		alg::sort(std::begin(c), std::end(c), border);
	}
}
using namespace std;


int n;
int a[100];
vector<int> b;
set<int> c;
int main() {
	cin >> n; 
	b.resize(n);
	for (int i = 0; i < n; i++) cin >> b[i];
	alg::sort(b, 0);
	for (int i = 0; i < n; i++) cout << b[i] << " ";
	return 0;
}
/*
10
1 5 2 8 2 9 3 2 6 1
*/
