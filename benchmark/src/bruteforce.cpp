#include <iostream>
#include <vector>

using namespace std;

class NaiveSolution {
private:
    int n;
    vector<long long> a;

public:
    NaiveSolution(int n, const vector<long long>& initial_a) {
        this->n = n;
        this->a = initial_a;
    }

    void update_point(int pos, long long val) {
        a[pos] += val;
    }

    long long get_prefix(int pos) {
        long long res = 0;
        for (int i = 1; i <= pos; i++) {
            res += a[i];
        }
        return res;
    }
};

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    int n, q;
    if (!(cin >> n >> q)) return 0;

    vector<long long> a(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> a[i];

    NaiveSolution naive(n, a);

    while (q--) {
        int type; cin >> type;
        if (type == 1) {
            int i; long long x;
            cin >> i >> x;
            naive.update_point(i, x);
        } else {
            int pos; cin >> pos;
            cout << naive.get_prefix(pos) << "\n";
        }
    }
    return 0;
}