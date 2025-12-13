#ifndef DSU_ARRAY_H
#define DSU_ARRAY_H
#include <vector>
#include <numeric>

class DSUArray {
private:
    std::vector<int> _component_id;
public:
    DSUArray(int size);
    int Find(int x);
    void UnionSet(int x, int y);
    bool IsConnected(int x, int y);
};
#endif
