#include "polynomial_hash.h"


long long p_hash(const unsigned char *s, size_t len, unsigned long long p, unsigned long long q){
	// p_hash(s) = sum from (i = 0) to (n - 1) s[i] * p^i (mod q)
	long long res_hash = 0;
	for (int i = 0; i < len; ++i){
		res_hash = (res_hash * p + s[i]) % q; //Horner's method: H = (((s[0] * p + s[1]) * p + s[2]) * p + ... )
	}
	return res_hash;
}

