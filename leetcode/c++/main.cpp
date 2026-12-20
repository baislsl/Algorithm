#include <bits/stdc++.h>
using namespace std;

struct Point {
    int x, y, id;
};

struct SegTree {
    int n;
    vector<pair<int,int>> tree; // (y, point_id)，按 y 最大维护
    SegTree(int n): n(n), tree(4*n, {-1,-1}) {}

    void update(int idx, pair<int,int> val, int node, int l, int r) {
        if (l == r) {
            tree[node] = max(tree[node], val);
            return;
        }
        int mid = (l + r) >> 1;
        if (idx <= mid) update(idx, val, node<<1, l, mid);
        else update(idx, val, node<<1|1, mid+1, r);
        tree[node] = max(tree[node<<1], tree[node<<1|1]);
    }
    void update(int idx, pair<int,int> val) {
        update(idx, val, 1, 0, n-1);
    }

    pair<int,int> query(int ql, int qr, int node, int l, int r) {
        if (ql > r || qr < l) return {-1,-1};
        if (ql <= l && r <= qr) return tree[node];
        int mid = (l + r) >> 1;
        return max(query(ql, qr, node<<1, l, mid),
                   query(ql, qr, node<<1|1, mid+1, r));
    }
    pair<int,int> query(int ql, int qr) {
        if (ql > qr) return {-1,-1};
        return query(ql, qr, 1, 0, n-1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Point> pts(n);
    for (int i=0;i<n;i++) {
        cin >> pts[i].x >> pts[i].y;
        pts[i].id = i+1; // 保留原始编号
    }

    // 离散化 y
    vector<int> ys;
    for (auto &p: pts) ys.push_back(p.y);
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    for (auto &p: pts) {
        p.y = lower_bound(ys.begin(), ys.end(), p.y) - ys.begin();
    }

    // 按 x 排序
    sort(pts.begin(), pts.end(), [](auto &a, auto &b){
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });

    SegTree st(ys.size());

    vector<pair<int,int>> ans;
    for (auto &p: pts) {
        // 查询比当前 y 小的最大 y 的点
        auto best = st.query(0, p.y-1);
        if (best.second != -1) {
            ans.push_back({best.second, p.id});
        }
        // 插入当前点
        st.update(p.y, {ys[p.y], p.id});
    }

    // 输出
    cout << ans.size() << "\n";
    for (auto &e: ans) {
        cout << e.first << " " << e.second << "\n";
    }
}