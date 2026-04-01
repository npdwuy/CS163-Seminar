#include <fenwick-tree-sum.h>
using namespace std;

// Least Significant Bit of n
int LBS(int n){
    return n & (-n);
}

fenwick::fenwick(int n){
    fenwick::n = n;
    fenwick::tree.assign(n + 1, 0);
}

void fenwick::update_point(int pos, int val) {
    for(int i = pos; i <= n; i += LBS(i)) {
        tree[i] += val;
    }
}

long long fenwick::get_prefix(int pos) {
    long long res = 0;
    for(int i = pos; i > 0; i -= LBS(i)) {
        res += tree[i];
    }
    return res;
}

long long fenwick::get_range(int l, int r) {
    return get_prefix(r) - get_prefix(l - 1);
}