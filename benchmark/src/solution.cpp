#include "solution.h"
using namespace std;

// NaiveSolution 
NaiveSolution::NaiveSolution(int n, const vector<long long> &initial_a) {
    this->n = n;
    this->a = initial_a;
}

void NaiveSolution::update_point(int pos, long long val) {
    a[pos] += val;
}

long long NaiveSolution::get_prefix(int pos) {
    long long res = 0;
    for (int i = 1; i <= pos; i++) {
        res += a[i];
    }
    return res;
}

// FenwickTree 
int FenwickTree::LSB(int i) {
    return i & (-i);
}

FenwickTree::FenwickTree(int n, const vector<long long> &a) {
    this->n = n;
    this->tree.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        update_point(i, a[i]);
    }
}

void FenwickTree::update_point(int pos, long long val) {
    for (int i = pos; i <= n; i += LSB(i)) {
        tree[i] += val;
    }
}

long long FenwickTree::get_prefix(int pos) {
    long long res = 0;
    for (int i = pos; i > 0; i -= LSB(i)) {
        res += tree[i];
    }
    return res;
}

long long FenwickTree::get_range(int l, int r) {
    if (l > r) return 0;
    return get_prefix(r) - get_prefix(l - 1);
}

// PrefixSum 
PrefixSum::PrefixSum(int n, const vector<long long> &a) {
    this->n = n;
    p.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        p[i] = p[i - 1] + a[i];
    }
}

void PrefixSum::update_point(int pos, long long val) {
    for (int i = pos; i <= n; i++) {
        p[i] += val;
    }
}

long long PrefixSum::get_prefix(int pos) {
    return p[pos];
}

// SegmentTree 
void SegmentTree::build(int id, int u, int v, const vector<long long> &a) {
    if (u == v) {
        tree[id] = a[u];
        return;
    }
    int mid = (u + v) / 2;
    build(2 * id, u, mid, a);
    build(2 * id + 1, mid + 1, v, a);
    tree[id] = tree[2 * id] + tree[2 * id + 1];
}

void SegmentTree::update(int id, int u, int v, int pos, long long val) {
    if (u == v) {
        tree[id] += val;
        return;
    }
    int mid = (u + v) / 2;
    if (pos <= mid) update(2 * id, u, mid, pos, val);
    else update(2 * id + 1, mid + 1, v, pos, val);
    tree[id] = tree[2 * id] + tree[2 * id + 1];
}

long long SegmentTree::query(int id, int u, int v, int l, int r) {
    if (r < u || v < l) return 0;
    if (l <= u && v <= r) return tree[id];
    int mid = (u + v) / 2;
    return query(2 * id, u, mid, l, r) + 
           query(2 * id + 1, mid + 1, v, l, r);
}

SegmentTree::SegmentTree(int n, const vector<long long> &a) {
    this->n = n;
    tree.assign(4 * n + 1, 0);
    build(1, 1, n, a);
}

void SegmentTree::update_point(int pos, long long val) {
    update(1, 1, n, pos, val);
}

long long SegmentTree::get_prefix(int pos) {
    return query(1, 1, n, 1, pos);
}