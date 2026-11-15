#include <Auto_preprocess.h>
#include <type_traits>
#include <numeric>


namespace alg {
	template<typename _An, typename _Bn, typename _Cn>
	_Cn qmi(const _An& x, _Bn p, const _Cn& mod) {
		if (mod == 0) {
			throw "mod mustn't is zero!";
		}
		_Cn t = 1, k = x % mod;
		while (p > 0) {
			if (p & 1) t = ((__int128)t * k) % mod;
			k = ((__int128)k * k) % mod;
			p >>= 1;
		}
		return (t % mod + mod) % mod;
	}
}
