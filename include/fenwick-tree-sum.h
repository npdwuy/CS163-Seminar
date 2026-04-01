#include <vector>
using namespace std;

class fenwick {
private:
    int n;
    vector<long long> tree;
    fenwick(int n);
public:
    void update_point(int pos, int val);
    long long get_prefix(int pos);
    long long get_range(int l, int r);
};