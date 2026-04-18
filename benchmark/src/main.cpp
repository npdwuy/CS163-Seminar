#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <chrono>
#include <cstdlib>
#include "solution.h"

using namespace std;
using namespace std::chrono;

size_t mem_alloc = 0;
bool track_mem = false;

void* operator new(size_t sz) {
    if (track_mem) mem_alloc += sz;
    return malloc(sz);
}

void operator delete(void* p) noexcept { free(p); }
void operator delete(void* p, size_t) noexcept { free(p); }

struct Query {
    int type, p1;
    long long p2;
};

struct Result {
    double t_ms, m_mb;
};

string fmt(Result r) {
    if (r.t_ms == -2.0) return "TLE (>60s)";
    if (r.t_ms == -1.0) return "WA";
    stringstream ss; 
    ss << fixed << setprecision(1) << r.t_ms << "ms|" << setprecision(2) << r.m_mb << "MB";
    return ss.str();
}

template<typename T>
Result run(int n, const vector<long long> &a, const vector<Query> &qList, long long expected) {
    mem_alloc = 0;
    track_mem = true;
    T ds(n, a);
    track_mem = false; 
    
    double m_mb = mem_alloc / 1048576.0; // 1024 * 1024

    auto start = high_resolution_clock::now();
    bool ok = true;
    long long id = 1, res = 0;
    
    for (size_t i = 0; i < qList.size(); ++i) {
        if (qList[i].type == 1) {
            ds.update_point(qList[i].p1, qList[i].p2);
        } else {
            long long val = ds.get_prefix(qList[i].p1);
            res = (res + val % 1000000007 * id % 1000000007 * id) % 1000000007;
        }
        ++id;
        
        if ((i & 1023) == 0) {
            auto curr = high_resolution_clock::now();
            if (duration_cast<seconds>(curr - start).count() > 60) return {-2.0, m_mb}; 
        }
    }

    auto end = high_resolution_clock::now();
    if (res != expected) ok = false;
    if (!ok) return {-1.0, m_mb}; 
    
    double t_ms = duration<double, milli>(end - start).count();
    return {t_ms, m_mb};
}

int main() {
    ofstream csv("benchmark_results.csv");
    csv << "Test,N,Naive_T,Naive_M,Pre_T,Pre_M,Fen_T,Fen_M,Seg_T,Seg_M\n";

    cout << left << setw(10) << "Test" 
         << setw(10) << "N"
         << setw(20) << "Naive" 
         << setw(20) << "PrefixSum" 
         << setw(20) << "Fenwick" 
         << setw(20) << "SegmentTree" << "\n";
    cout << string(96, '-') << "\n";

    for (int i = 1; ; i++) {
        stringstream ss;
        ss << setfill('0') << setw(2) << i;
        string tc = ss.str();

        ifstream fin("../dataset/" + tc);
        if (!fin) break;

        int n, q;
        fin >> n >> q;
        vector<long long> a(n + 1);
        for (int j = 1; j <= n; j++) fin >> a[j];

        vector<Query> qList(q);
        for (int j = 0; j < q; j++) {
            fin >> qList[j].type;
            if (qList[j].type == 1) fin >> qList[j].p1 >> qList[j].p2;
            else fin >> qList[j].p1;
        }
        fin.close();

        ifstream fans("../dataset/" + tc + ".a");
        long long expected;
        fans >> expected;
        fans.close();

        Result rn = run<NaiveSolution>(n, a, qList, expected);
        Result rp = run<PrefixSum>(n, a, qList, expected);
        Result rf = run<FenwickTree>(n, a, qList, expected);
        Result rs = run<SegmentTree>(n, a, qList, expected);

        cout << left << setw(10) << tc 
             << setw(10) << n
             << setw(20) << fmt(rn)
             << setw(20) << fmt(rp)
             << setw(20) << fmt(rf)
             << setw(20) << fmt(rs) << "\n";

        csv << tc << "," << n << "," 
            << rn.t_ms << "," << rn.m_mb << ","
            << rp.t_ms << "," << rp.m_mb << ","
            << rf.t_ms << "," << rf.m_mb << ","
            << rs.t_ms << "," << rs.m_mb << "\n";
    }

    return 0;
}