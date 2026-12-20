#include "Comb.hpp"
#include "CoordinateCompression.hpp"
#include "DSU.hpp"
#include "Dijkstra.hpp"
#include "FenwickTree.hpp"
#include "KMP.hpp"
#include "Kruskal.hpp"
#include "LCA.hpp"
#include "LIS.hpp"
#include "LazySegmentTree.hpp"
#include "Manacher.hpp"
#include "Mod.hpp"
#include "PrefixSum2D.hpp"
#include "PrimeTable.hpp"
#include "SegmentTree.hpp"
#include "SparseTable.hpp"
#include "TopologicalSort.hpp"
#include "Trie.hpp"
#include "ZFunction.hpp"
#include "common.hpp"

#include <bits/stdc++.h>

using namespace std;

template<typename Exception, typename F>
void expectThrow(F run) {
    try {
        run();
    } catch (const Exception &) {
        return;
    }
    assert(false && "Expected exception");
}

void testComb() {
    const Comb<long long> exact(65);
    assert(exact(0, 0) == 1 && exact(64, 32) == 1832624140942590534LL);
    assert(exact(5, -1) == 0 && exact(2, 3) == 0);
    for (int mod: {1, 2, 6, 1000000007, INT_MAX}) {
        Comb<int> c(65, mod);
        for (int i = 0; i < 65; ++i) {
            for (int j = 0; j <= i; ++j) assert(c(i, j) == exact(i, j) % mod);
        }
    }
    expectThrow<overflow_error>([] { Comb<int> c(35); });
    expectThrow<out_of_range>([&] { exact(65, 1); });
}

void testDSU() {
    assert(DSU(0).groupCount() == 0);
    DSU dsu(6);
    assert(dsu.unite(0, 1) && dsu.unite(2, 3) && dsu.unite(2, 0));
    assert(!dsu.unite(3, 1) && !dsu.unite(4, 4));
    assert(dsu.groupCount() == 3 && dsu.find(1) == dsu.find(3));
    assert(dsu.unite(4, 2) && dsu.unite(1, 5));
    assert(dsu.groupCount() == 1);
}

void testMod() {
    Mod<int> md(1000000007);
    assert(md.power(1000000006, 2) == 1 && md.power(-2, 3) == 999999999);
    assert(md.mod_inverse(-1) == 1000000006 && md.mod_inverse(0) == -1);
    assert(Mod<int>(1).power(0, 0) == 0);
    assert(Mod<int>(12).mod_inverse(5) == 5 && Mod<int>(12).mod_inverse(6) == -1);
    int x, y;
    assert(md.extended_gcd(12, 18, x, y) == 6 && 12 * x + 18 * y == 6);
    Mod<long long> wide(LLONG_MAX);
    assert(wide.power(LLONG_MAX - 2, 2) == 4);
    assert(wide.mod_inverse_egcd(2) == LLONG_MAX / 2 + 1);
    wide.mod = (1LL << 61) - 1;
    assert(wide.get_inverses(2)[2] == (1LL << 60));
    md.mod = 101;
    auto inv = md.get_inverses(100);
    for (int i = 1; i <= 100; ++i) {
        assert(inv[i] == md.mod_inverse(i) && i * inv[i] % 101 == 1);
    }
    expectThrow<invalid_argument>([&] { md.power(3, -1); });
    expectThrow<invalid_argument>([&] { md.get_inverses(101); });
}

void testPrimeTable() {
    expectThrow<invalid_argument>([] { PrimeTable pt(-1); });
    PrimeTable empty(0);
    assert(!empty.isP(0) && !empty.isP(1) && empty.factorize(1).empty());
    const PrimeTable pt(100);
    assert(!pt.isP(-3) && pt.primes.size() == 25);
    for (int x = 1; x <= 10000; ++x) {
        int rest = x;
        map<int, int> expected;
        for (int p = 2; p * p <= rest; ++p) {
            while (rest % p == 0) {
                ++expected[p];
                rest /= p;
            }
        }
        if (rest > 1) ++expected[rest];
        assert(pt.factorize(x) == expected);
        assert(pt.isP(x) == (expected.count(x) != 0));
    }
    expectThrow<invalid_argument>([&] { pt.factorize(0); });
    expectThrow<out_of_range>([&] { pt.isP(101 * 101); });
    const PrimeTable large(50000);
    assert(large.isP(INT_MAX) && large.factorize(INT_MAX).at(INT_MAX) == 1);
}

void testSegmentTree() {
    SegmentTree<int> empty({}, plus<int>(), 0);
    empty.update(0, 1);
    assert(empty.query(0, 0) == 0);
    // 字符串拼接满足结合律但不满足交换律，能检查左右合并顺序。
    SegmentTree<string> text({"a", "b", "c", "d"}, plus<string>(), "");
    text.update(1, "xy");
    text.update(-1, "!");
    text.update(4, "!");
    assert(text.query(0, 3) == "axycd" && text.query(1, 2) == "xyc");
    assert(text.query(1, 0).empty());
}

void testSparseTable() {
    auto minimum = [](int a, int b) { return min(a, b); };
    SparseTable<int> empty({}, minimum);
    expectThrow<out_of_range>([&] { empty.query(0, 0); });
    vector<int> a = {4, 2, 3, -1, 0, 7, -2, 8, 5};
    const SparseTable<int> st(a, minimum);
    for (int i = 0; i < 9; ++i) {
        for (int j = i; j < 9; ++j) {
            assert(st.query(i, j) == *min_element(a.begin() + i, a.begin() + j + 1));
        }
    }
    expectThrow<out_of_range>([&] { st.query(2, 1); });
}

void testLazySegmentTree() {
    auto empty = LazySegmentTree<int>::createAddLazySegmentTree({});
    empty.update(0, 1, 5);
    assert(empty.query(0, 1) == 0);
    auto neg = LazySegmentTree<double>::createMaxLazySegmentTree({-4.5, -3.5});
    assert(neg.query(0, 0) == -4.5);

    // 同一组操作分别按区间加和区间赋值执行，用朴素数组核对三种工厂。
    mt19937 rng(100);
    vector<int> added(37, -1), assigned = added;
    auto sum = LazySegmentTree<int>::createAddLazySegmentTree(added);
    auto mn = LazySegmentTree<int>::createMinLazySegmentTree(assigned);
    auto mx = LazySegmentTree<int>::createMaxLazySegmentTree(assigned);
    for (int i = 0; i < 1000; ++i) {
        int l = rng() % added.size(), r = rng() % added.size();
        if (l > r) swap(l, r);
        if (i % 3) {
            int val = static_cast<int>(rng() % 11) - 5;
            sum.update(l, r, val);
            mn.update(l, r, val);
            mx.update(l, r, val);
            for (int j = l; j <= r; ++j) {
                added[j] += val;
                assigned[j] = val;
            }
        } else {
            assert(sum.query(l, r) == accumulate(added.begin() + l, added.begin() + r + 1, 0));
            auto bounds = minmax_element(assigned.begin() + l, assigned.begin() + r + 1);
            assert(mn.query(l, r) == *bounds.first && mx.query(l, r) == *bounds.second);
        }
    }
}

void testKMP() {
    assert(KMP::find("", "aba").empty() && KMP::find("abc", "").empty());
    assert(KMP::find("aa", "aaaa") == vector<size_t>({0, 1, 2}));
    assert(KMP::find("abcab", "asdabcabcababqwe") == vector<size_t>({3, 6}));
    assert(KMP::find("ababac", "ababababac") == vector<size_t>({4}));
    string large(1000000, 'a');
    assert(KMP::find(large, large) == vector<size_t>({0}));
}

void testCommon() {
    int v = 3;
    assert(ckmin(v, 2) && v == 2 && !ckmin(v, 2));
    assert(ckmax(v, 5) && v == 5 && !ckmax(v, 4));
    ostringstream output;
    auto old = cout.rdbuf(output.rdbuf());
    _print("x", vector<bool>{true, false}, 42);
    _print(make_pair(3, vector<vector<bool> >{{true}, {false}}));
    cout.rdbuf(old);
    assert(output.str() == "\"x\", {true, false}, 42\n{3, {{true}, {false}}}\n");
}

void testCoordinateCompression() {
    CoordinateCompression<int> ys({30, -5, 30, 8});
    assert(ys.size() == 3 && ys[0] == -5 && ys[2] == 30);
    assert(ys.rank(8) == 1 && ys.rank(9) == 2);
    assert(ys.rank(-10) == 0 && ys.rank(31) == 3);
    assert(CoordinateCompression<int>({}).rank(1) == 0);
}

void testFenwickTree() {
    FenwickTree<long long> bit(vector<int>{INT_MAX, 0, INT_MAX});
    assert(bit.query(0, 2) == 2LL * INT_MAX);
    bit.add(0, -INT_MAX);
    assert(bit.prefixSum(-1) == 0 && bit.query(0, 1) == 0);
    assert(bit.lowerBound(1) == 2 && bit.lowerBound(INT_MAX) == 2);
    assert(bit.lowerBound(INT_MAX + 1LL) == 3);
    assert(FenwickTree<int>(0).lowerBound(1) == 0);

    mt19937 rng(42);
    vector<int> a(31);
    FenwickTree<int> freq(a);
    for (int i = 0; i < 500; ++i) {
        int l = rng() % a.size(), r = rng() % a.size();
        ++a[l];
        freq.add(l, 1);
        if (l > r) swap(l, r);
        assert(freq.query(l, r) == accumulate(a.begin() + l, a.begin() + r + 1, 0));
        vector<int> sums(a.size());
        partial_sum(a.begin(), a.end(), sums.begin());
        int k = rng() % (i + 3);
        assert(freq.lowerBound(k) == lower_bound(sums.begin(), sums.end(), k) - sums.begin());
    }
}

void testPrefixSum2D() {
    vector<vector<int> > a = {{1, -2, 3}, {4, 5, 6}};
    PrefixSum2D<long long> sum(a);
    assert(sum.query(0, 0, 1, 2) == 17);
    assert(sum.query(0, 1, 1, 2) == 12);
    assert(sum.query(0, 1, 0, 1) == -2);
    assert(sum.query(1, 0, 1, 1) == 9);
    PrefixSum2D<long long> wide({{INT_MAX, INT_MAX}});
    assert(wide.query(0, 0, 0, 1) == 2LL * INT_MAX);
}

void testLIS() {
    assert(LIS<int>::indices({}).empty());
    assert(LIS<int>::indices({2, 2, 2}).size() == 1);
    assert(LIS<int>::indices({2, 2, 2}, false).size() == 3);
    // 用 O(n^2) 动态规划核对最优长度，同时检查恢复出的下标和元素顺序。
    mt19937 rng(123);
    for (int n = 1; n <= 60; ++n) {
        vector<int> a(n);
        for (int &x: a) x = rng() % 10;
        for (bool strict: {true, false}) {
            auto idx = LIS<int>::indices(a, strict);
            vector<int> dp(n, 1);
            auto valid = [&](int i, int j) { return strict ? a[i] < a[j] : a[i] <= a[j]; };
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < i; ++j) {
                    if (valid(j, i)) dp[i] = max(dp[i], dp[j] + 1);
                }
            }
            assert(static_cast<int>(idx.size()) == *max_element(dp.begin(), dp.end()));
            for (size_t i = 1; i < idx.size(); ++i) {
                assert(idx[i - 1] < idx[i] && valid(idx[i - 1], idx[i]));
            }
        }
    }
}

void testDijkstra() {
    Dijkstra<long long> g(5);
    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 3);
    g.addEdge(2, 1, 0);
    g.addEdge(1, 3, 7);
    g.addEdge(1, 3, 2);
    g.addEdge(3, 0, LLONG_MAX - 1);  // 经过该边会溢出
    assert(g.query(0) == vector<long long>({0, 3, 3, 5, LLONG_MAX}));
    assert(g.query(2) == vector<long long>({LLONG_MAX, 0, 0, 2, LLONG_MAX}));
    assert(g.query(4)[0] == LLONG_MAX);
}

void testKruskal() {
    Kruskal<int> g(4);
    g.addEdge(0, 0, -10);
    g.addEdge(0, 1, 4);
    g.addEdge(0, 1, -2);
    g.addEdge(0, 2, 3);
    g.addEdge(1, 2, 1);
    auto forest = g.build();
    assert(forest.components == 2 && forest.weight == -1 && forest.edges.size() == 2);
    g.addEdge(2, 3, 5);
    auto tree = g.build();
    assert(tree.components == 1 && tree.weight == 4 && tree.edges.size() == 3);
    assert(tree.edges[0].u == 0 && tree.edges[0].v == 1 && tree.edges[0].weight == -2);
    assert(Kruskal<int>(1).build().components == 1);
}

void testLCA() {
    LCA tree({{1, 2}, {0, 3, 4}, {0}, {1}, {1}});
    assert(tree.query(3, 4) == 1 && tree.query(2, 4) == 0);
    assert(tree.query(1, 3) == 1 && tree.query(3, 3) == 3);
    assert(tree.kthAncestor(4, 0) == 4 && tree.kthAncestor(4, 2) == 0);
    assert(tree.kthAncestor(4, 3) == -1 && tree.distance(3, 2) == 3);
    vector<vector<int> > chain(100001);
    for (int i = 1; i <= 100000; ++i) chain[i].push_back(i - 1);
    LCA path(chain, 100000);
    assert(path.kthAncestor(0, 100000) == 100000 && path.query(0, 12345) == 12345);
}

void testTopologicalSort() {
    vector<int> order;
    TopologicalSort g(4);
    g.addEdge(0, 2);
    g.addEdge(0, 2);
    g.addEdge(1, 2);
    g.addEdge(2, 3);
    assert(g.sort(order) && order.size() == 4);
    assert(order[2] == 2 && order[3] == 3);
    assert(g.sort(order) && order.size() == 4);
    g.addEdge(3, 1);
    assert(!g.sort(order) && order.empty());
    assert(TopologicalSort(0).sort(order) && order.empty());
}

void testTrie() {
    Trie trie;
    trie.insert("apple");
    trie.insert("app");
    trie.insert("app");
    trie.insert("");
    assert(trie.count("") == 1 && trie.countPrefix("") == 4);
    assert(trie.count("ap") == 0 && trie.countPrefix("ap") == 3);
    assert(trie.count("app") == 2 && trie.countPrefix("z") == 0);
    assert(trie.erase("app") && trie.erase("app") && !trie.erase("app"));
    assert(trie.countPrefix("app") == 1 && trie.count("apple") == 1);
    assert(trie.erase("") && trie.countPrefix("") == 1);
}

// 穷举长度不超过 9 的二进制串，逐位置比较前缀，逐区间检查回文。
void testStrings() {
    for (int n = 0; n <= 9; ++n) {
        for (int mask = 0; mask < (1 << n); ++mask) {
            string s(n, 'a');
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) s[i] = 'b';
            }
            auto z = ZFunction::compute(s);
            assert(z.size() == s.size());
            Manacher m(s);
            int longest = 0;
            for (int l = 0; l < n; ++l) {
                int k = 0;
                while (l + k < n && s[l + k] == s[k]) ++k;
                assert(z[l] == k);
                for (int r = l; r < n; ++r) {
                    string t = s.substr(l, r - l + 1);
                    bool palindrome = t == string(t.rbegin(), t.rend());
                    assert(m.isPalindrome(l, r) == palindrome);
                    if (palindrome) longest = max(longest, r - l + 1);
                }
            }
            assert(m.longestLength() == longest);
        }
    }
}

int main() {
    testComb();
    testDSU();
    testMod();
    testPrimeTable();
    testSegmentTree();
    testSparseTable();
    testLazySegmentTree();
    testKMP();
    testCommon();
    testCoordinateCompression();
    testFenwickTree();
    testPrefixSum2D();
    testLIS();
    testDijkstra();
    testKruskal();
    testLCA();
    testTopologicalSort();
    testTrie();
    testStrings();
    cout << "All module tests passed.\n";
}
