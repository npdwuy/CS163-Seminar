#include <iostream>
#include <vector>

using namespace std;

class FenwickTree {
private:
    int n;
    vector<long long> tree;

    int LSB(int i) {
        return i & (-i);
    }

public:
    FenwickTree(int n) {
        this->n = n;
        this->tree.assign(n + 1, 0);
    }

    void update_point(int pos, long long val) {
        for (int i = pos; i <= n; i += LSB(i)) {
            tree[i] += val;
        }
    }

    long long get_prefix(int pos) {
        long long res = 0;
        for (int i = pos; i > 0; i -= LSB(i)) {
            res += tree[i];
        }
        return res;
    }

    long long get_range(int l, int r) {
        if (l > r) return 0;
        return get_prefix(r) - get_prefix(l - 1);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q)) return 0;

    FenwickTree ft(n);

    // Đọc dữ liệu -> update tree
    for (int i = 1; i <= n; ++i) {
        long long a_i;
        cin >> a_i;
        ft.update_point(i, a_i);
    }

    // Xử lý truy vấn
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) { // Truy vấn update
            int i;
            long long x;
            cin >> i >> x;
            ft.update_point(i, x);
        } 
        else if (type == 2) { // Truy vấn get
            int pos;
            cin >> pos;
            cout << ft.get_prefix(pos) << "\n";
        }
    }

    return 0;
}