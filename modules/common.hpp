//
// Created by baislsl on 2025/7/1.
//

#ifndef COMMON_H
#define COMMON_H

#include <bits/stdc++.h>
using namespace std;

inline void __print(int x) { cout << x; }
inline void __print(long x) { cout << x; }
inline void __print(long long x) { cout << x; }
inline void __print(unsigned x) { cout << x; }
inline void __print(unsigned long x) { cout << x; }
inline void __print(unsigned long long x) { cout << x; }
inline void __print(float x) { cout << x; }
inline void __print(double x) { cout << x; }
inline void __print(long double x) { cout << x; }
inline void __print(char x) { cout << '\'' << x << '\''; }
inline void __print(const char *x) { cout << '\"' << x << '\"'; }
inline void __print(const string &x) { cout << '\"' << x << '\"'; }
inline void __print(bool x) { cout << (x ? "true" : "false"); }
inline void __print(const vector<bool> &x) {
    cout << '{';
    for (auto it = x.begin(); it != x.end(); ++it) {
        if (it != x.begin()) cout << ", ";
        __print(static_cast<bool>(*it));
    }
    cout << '}';
}

template <size_t N>
inline void __print(const bitset<N>& x) { cout << x; }

template <typename T>
inline void __print(const T &x);
template <typename T, typename V>
inline void __print(const pair<T, V> &x);

template <typename T, typename V>
inline void __print(const pair<T, V> &x) {
    cout << '{';
    __print(x.first);
    cout << ", ";
    __print(x.second);
    cout << '}';
}

template <typename T>
inline void __print(const T &x) {
    int f = 0;
    cout << '{';
    for (const auto &i : x) cout << (f++ ? ", " : ""), __print(i);
    cout << "}";
}

// _print(1, vector<bool>{true, false}) 输出 1, {true, false} 并换行。
inline void _print() { cout << "\n"; }
template <typename T, typename... V>
void _print(const T &t, const V &...v) {
    __print(t);
    if (sizeof...(v)) cout << ", ";
    _print(v...);
}

// 仅在改进最优值时赋值并返回 true，便于同时更新方案。
template<typename T>
bool ckmin(T &a, const T &b) {
    if (!(b < a)) return false;
    a = b;
    return true;
}

template<typename T>
bool ckmax(T &a, const T &b) {
    if (!(a < b)) return false;
    a = b;
    return true;
}

#endif //COMMON_H
