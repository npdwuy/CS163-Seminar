#include <iostream>
#include <vector>

using namespace std;

class PrefixSum {
private:
    int n;
    vector<long long> p;

public:
    PrefixSum(int n, const vector<long long>& a) {
        this->n = n;
        p.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            p[i] = p[i - 1] + a[i];
        }
    }

    void update_point(int pos, long long val) {
        for (int i = pos; i <= n; i++) {
            p[i] += val;
        }
    }

    long long get_prefix(int pos) {
        return p[pos];
    }
};

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<long long> a(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    PrefixSum ps(n, a);

    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int i; long long x;
            cin >> i >> x;
            ps.update_point(i, x);
        } 
        else {
            int pos; cin >> pos;
            cout << ps.get_prefix(pos) << "\n";
        }
    }
    return 0;
}