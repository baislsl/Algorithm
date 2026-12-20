//
// Created by baislsl on 2025/8/1.
//

#ifndef MOD_HPP
#define MOD_HPP

#include <bits/stdc++.h>

/*
整数模运算，T 使用有符号 int 或 long long，要求 mod > 0。
快速幂将指数按二进制拆分，逐位决定是否乘上当前幂，同时将底数平方。
扩展欧几里得算法求出 ax + mod*y = gcd(a, mod)，当最大公约数为 1 时，
x 对 mod 的非负余数就是逆元。两种单点逆元接口均支持合数模数。
快速幂需要 O(log b) 次模乘，单点逆元 O(log mod)，批量逆元 O(n) 次模乘。

    Mod<int> md(11);
    assert(md.power(-2, 3) == 3 && md.mod_inverse(3) == 4);
    auto inv = md.get_inverses(5);  // 下标 1 到 5 对应 1, 6, 4, 3, 9

    Mod<long long> composite(12);
    assert(composite.mod_inverse_egcd(5) == 5);
    assert(composite.mod_inverse(6) == -1);  // 不互质
*/
template<typename T>
class Mod {
private:
    T normalize(T a) const {
        a %= mod;
        return a < 0 ? a + mod : a;
    }

    // a 和 b 已在 [0, mod) 内，先扩宽再乘，避免中间结果溢出。
    T multiply(T a, T b) const {
        if (sizeof(T) <= 4) return 1LL * a * b % mod;
#ifdef __SIZEOF_INT128__
        return static_cast<__int128_t>(a) * b % mod;
#else
        // 没有 128 位整数时按位累加，每次加法前先判断是否需要减去 mod。
        T result = 0;
        while (b) {
            if (b & 1) result = result >= mod - a ? result - (mod - a) : result + a;
            a = a >= mod - a ? a - (mod - a) : a + a;
            b >>= 1;
        }
        return result;
#endif
    }

public:
    T mod;

    Mod(T mod = std::numeric_limits<T>::max()) : mod(mod) {
        static_assert(std::numeric_limits<T>::is_integer && std::numeric_limits<T>::is_signed,
                      "Mod requires a signed integer type");
    }

    // ax + by = gcd(a, b)，a 和 b 为非负整数
    T extended_gcd(T a, T b, T &x, T &y) const {
        if (b == 0) {
            x = 1;
            y = 0;
            return a;
        }
        T x1, y1;
        T g = extended_gcd(b, a % b, x1, y1);
        x = y1;
        y = x1 - (a / b) * y1;
        return g;
    }

    T mod_inverse_egcd(T a) const {
        if (mod <= 1) return -1;
        T x, y;
        T g = extended_gcd(normalize(a), mod, x, y);
        return g == 1 ? normalize(x) : -1;
    }

    T power(T a, T b) const {
        if (mod <= 0 || b < 0) throw std::invalid_argument("power requires mod > 0 and b >= 0");
        T result = 1 % mod;
        a = normalize(a);
        while (b) {
            if (b & 1) result = multiply(result, a);
            a = multiply(a, a);
            b >>= 1;
        }
        return result;
    }

    T mod_inverse(T a) const {
        return mod_inverse_egcd(a);
    }

    // 要求 mod 为素数且 0 <= n < mod。由 mod = q*i + r 可得 inv[i] = -q*inv[r]。
    // 只使用下标 1 到 n，inv[0] 为占位值。
    std::vector<T> get_inverses(int n) const {
        if (mod <= 1 || n < 0 || n >= mod) throw std::invalid_argument("invalid inverse range");
        std::vector<T> inv(n + 1LL);
        if (n) inv[1] = 1;
        for (long long i = 2; i <= n; ++i) {
            if (mod % i == 0) throw std::invalid_argument("inverse does not exist");
            inv[i] = multiply(mod - mod / i, inv[mod % i]);
        }
        return inv;
    }
};

#endif //MOD_HPP
