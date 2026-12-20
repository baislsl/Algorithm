//
// Created by baislsl on 2025/7/10.
//

#ifndef PRIMETABLE_HPP
#define PRIMETABLE_HPP

#include <bits/stdc++.h>
using namespace std;

/*
欧拉筛。枚举 i 和不超过 i 的最小质因子的素数 p，标记 i*p。
遇到第一个整除 i 的 p 即停止，从而每个合数只被它的最小质因子筛掉一次。
建表时间和空间 O(n)。表内判素 O(1)，表外判素和分解正整数用素数试除，
最坏 O(sqrt(x))，要求 n >= floor(sqrt(x))，否则抛出 out_of_range。

    PrimeTable pt(10);
    assert(pt.isP(7) && pt.isP(97) && !pt.isP(49));
    auto factors = pt.factorize(84);  // 2^2 * 3 * 7
    assert(factors[2] == 2 && factors[3] == 1 && factors[7] == 1);
*/
class PrimeTable {
private:
    vector<bool> isPrime; // false, false, true, true, false, true, ...

    void checkLimit(int x) const {
        if (x >= (n + 1LL) * (n + 1LL)) throw out_of_range("PrimeTable too small");
    }

public:
    vector<int> primes; // 2， 3， 5, ...
    int n;

    PrimeTable(int n) : n(n) {
        if (n < 0) throw invalid_argument("PrimeTable requires n >= 0");
        isPrime.assign(n + 1LL, true);
        isPrime[0] = false;
        if (n >= 1) isPrime[1] = false;
        for (long long i = 2; i <= n; ++i) {
            if (isPrime[i]) primes.push_back(i);
            for (int p: primes) {
                if (p * i > n) break;
                isPrime[p * i] = false;
                if (i % p == 0) break;
            }
        }
    }

    map<int, int> factorize(int x) const {
        if (x < 1) throw invalid_argument("factorize requires x > 0");
        if (x == 1) return {};
        checkLimit(x);
        map<int, int> factors;
        for (int p: primes) {
            if (1LL * p * p > x) break;
            while (x % p == 0) {
                factors[p]++;
                x /= p;
            }
        }
        if (x > 1) factors[x] = 1;
        return factors;
    }

    bool isP(int x) const {
        if (x < 2) return false;
        if (x <= n) return isPrime[x];
        checkLimit(x);

        for (auto p: primes) {
            if (1LL * p * p > x) return true;
            if (x % p == 0) return false;
        }
        return true;
    }
};

#endif //PRIMETABLE_HPP
