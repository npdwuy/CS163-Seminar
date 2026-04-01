#include <iostream>
#include <vector>

using namespace std;

class SegmentTree {
private:
    int n;
    vector<long long> tree;

    void build(int node, int start, int end, const vector<long long>& a) {
        if (start == end) {
            tree[node] = a[start];
            return;
        }
        int mid = (start + end) / 2;
        build(2 * node, start, mid, a);
        build(2 * node + 1, mid + 1, end, a);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void update(int node, int start, int end, int idx, long long val) {
        if (start == end) {
            tree[node] += val;
            return;
        }
        int mid = (start + end) / 2;
        if (idx <= mid) update(2 * node, start, mid, idx, val);
        else update(2 * node + 1, mid + 1, end, idx, val);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    long long query(int node, int start, int end, int l, int r) {
        if (r < start || end < l) return 0;
        if (l <= start && end <= r) return tree[node];
        int mid = (start + end) / 2;
        return query(2 * node, start, mid, l, r) + 
               query(2 * node + 1, mid + 1, end, l, r);
    }

public:
    SegmentTree(int n, const vector<long long>& a) {
        this->n = n;
        tree.assign(4 * n + 1, 0);
        build(1, 1, n, a);
    }

    void update_point(int pos, long long val) {
        update(1, 1, n, pos, val);
    }

    long long get_prefix(int pos) {
        return query(1, 1, n, 1, pos);
    }
};

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<long long> a(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    SegmentTree st(n, a);

    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int i; long long x;
            cin >> i >> x;
            st.update_point(i, x);
        } else {
            int pos; cin >> pos;
            cout << st.get_prefix(pos) << "\n";
        }
    }
    
    return 0;
}