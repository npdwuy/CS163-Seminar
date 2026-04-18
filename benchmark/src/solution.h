#ifndef SOLUTION_H
#define SOLUTION_H

#include <vector>

class NaiveSolution {
private:
    int n;
    std::vector<long long> a;
public:
    NaiveSolution(int n, const std::vector<long long>& initial_a);
    void update_point(int pos, long long val);
    long long get_prefix(int pos);
};

class FenwickTree {
private:
    int n;
    std::vector<long long> tree;
    int LSB(int i);
public:
    FenwickTree(int n, const std::vector<long long>& a);
    void update_point(int pos, long long val);
    long long get_prefix(int pos);
    long long get_range(int l, int r);
};

class PrefixSum {
private:
    int n;
    std::vector<long long> p;
public:
    PrefixSum(int n, const std::vector<long long>& a);
    void update_point(int pos, long long val);
    long long get_prefix(int pos);
};

class SegmentTree {
private:
    int n;
    std::vector<long long> tree;
    void build(int node, int start, int end, const std::vector<long long>& a);
    void update(int node, int start, int end, int idx, long long val);
    long long query(int node, int start, int end, int l, int r);
public:
    SegmentTree(int n, const std::vector<long long>& a);
    void update_point(int pos, long long val);
    long long get_prefix(int pos);
};

#endif 