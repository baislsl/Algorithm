#include "common.hpp"

using namespace std;


/**
 * Your ExamTracker object will be instantiated and called as such:
 * ExamTracker* obj = new ExamTracker();
 * obj->record(time,score);
 * long long param_2 = obj->totalScore(startTime,endTime);
 */
template<typename T>
class SegmentTree {
private:
    int n;
    vector<T> tree;
    function<T(const T &, const T &)> merge;
    T identity;

    void build(const vector<T> &data, int node, int l, int r) {
        if (l == r) {
            tree[node] = data[l];
            return;
        }
        int mid = (l + r) / 2;
        build(data, 2 * node, l, mid);
        build(data, 2 * node + 1, mid + 1, r);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    void updatePoint(int node, int l, int r, int idx, T val) {
        if (l == r) {
            tree[node] = val;
            return;
        }
        int mid = (l + r) / 2;
        if (idx <= mid)
            updatePoint(2 * node, l, mid, idx, val);
        else
            updatePoint(2 * node + 1, mid + 1, r, idx, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    T queryRange(int node, int l, int r, int ql, int qr) {
        if (qr < l || ql > r) return identity;
        if (ql <= l && r <= qr) return tree[node];
        int mid = (l + r) / 2;
        return merge(
            queryRange(2 * node, l, mid, ql, qr),
            queryRange(2 * node + 1, mid + 1, r, ql, qr)
        );
    }

public:
    SegmentTree(const vector<T> &data,
                function<T(const T &, const T &)> mergeFunc,
                T identityVal)
        : merge(mergeFunc), identity(identityVal) {
        n = data.size();
        tree.resize(4 * n);
        build(data, 1, 0, n - 1);
    }

    void update(int idx, T val) {
        updatePoint(1, 0, n - 1, idx, val);
    }

    // [l, r]
    T query(int l, int r) {
        return queryRange(1, 0, n - 1, l, r);
    }
};


class ExamTracker {
    using ll = long long;

private:
    int N = 1e5 + 10;
    vector<ll> time;
    vector<ll> score;
    SegmentTree<ll> st;
    int sz = 0;

public:
    ExamTracker() : time(N), score(N), st(score, std::plus<ll>(), 0) {
    }

    void record(int t, int s) {
        time[sz] = t;
        score[sz] = s;
        st.update(sz, s);
        sz++;
    }

    long long totalScore(int startTime, int endTime) {
        auto start = lower_bound(time.begin(), time.begin() + sz, startTime);
        auto end = upper_bound(time.begin(), time.begin() + sz, endTime);
        int l = start - this->time.begin(), r = end - this->time.begin() - 1;
        return st.query(l, r);
    }
};

int main() {
    ExamTracker s;
    s.record(1, 98);
    _print(s.totalScore(1, 1));
    s.record(5, 99);
    _print(s.totalScore(1, 3));
    _print(s.totalScore(1, 5));
    _print(s.totalScore(3, 4));
    _print(s.totalScore(2, 5));
    _print(s.totalScore(2, 5));

    _print();
}
