#ifndef DSU_TREE_H
#define DSU_TREE_H
#include <vector>
#include <numeric>

class DSUTree {
private:
    std::vector<int> _parent;
public:
    DSUTree(int size);
    int Find(int x);
    void UnionSet(int x, int y);
    bool IsConnected(int x, int y);
};
#endif
