#include <algorithm>
#include <concepts>
#include <numeric>
#include <ranges>
#include "type.hpp"


// 阶乘
constexpr auto factorial_lookup = std::views::iota(1)
| std::views::transform([](int n) {
	static unsigned long long fact = 1;
	fact *= n;
	return fact;
});
template <std::integral T>
constexpr inline T factorial(T x) {
	static_assert(x >= 0, "参数不应小于0");
	return factorial_lookup[x];
}

// 排列组合
template <std::integral T>
constexpr inline T A(T n, T m) {
	static_assert(n >= 0 || m >= 0, "参数不应小于0");
	return (n == m ? factorial(n) : factorial(n) / factorial(n - m));
}
template <std::integral T>
constexpr inline T C(T n, T m) {
	static_assert(n >= 0 || m >= 0, "参数不应小于0");
	return A(n, m) / factorial(m);
}

// 求和
template <typename ...Arg>
constexpr inline std::common_type_t<Arg...> sum(Arg ...arg) {
	static_assert(sizeof...(arg) >= 1, "至少要有一个参数");
	return (arg + ...);
}
template <std::ranges::range T>
constexpr auto sum(T&& rge) {
	return std::accumulate(std::ranges::begin(rge), std::ranges::end(rge),
		typename std::ranges::range_value_t<T>{});
}


template <typename ...Arg>
constexpr inline std::common_type_t<Arg...> max(Arg ...arg) {
	static_assert(sizeof...(arg) >= 2, "至少要有两个参数");
	return std::max({arg...});
}

template <typename ...Arg>
constexpr inline std::common_type_t<Arg...> min(Arg ...arg) {
	static_assert(sizeof...(arg) >= 2, "至少要有两个参数");
	static_assert(std::is_same_v<Arg..., std::common_type_t<Arg...>>, "参数无法转换为同一类型");
	static_assert(std::totally_ordered<std::common_type_t<Arg...>>, "类型无法比较");
	return std::min({arg...});
}


