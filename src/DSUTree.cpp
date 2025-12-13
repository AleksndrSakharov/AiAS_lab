#include "../include/DSUTree.h"

DSUTree::DSUTree(int n) : _parent(n) {
    std::iota(_parent.begin(), _parent.end(), 0);
}

int DSUTree::Find(int x) {
    if (_parent[x] == x) return x;
    return _parent[x] = Find(_parent[x]); // Path compression
}

void DSUTree::UnionSet(int x, int y) {
    int rootX = Find(x);
    int rootY = Find(y);
    if (rootX != rootY) {
        _parent[rootX] = rootY; // Naive link, no rank
    }
}

bool DSUTree::IsConnected(int x, int y) {
    return Find(x) == Find(y);
}
