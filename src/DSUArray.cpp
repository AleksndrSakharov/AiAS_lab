#include "../include/DSUArray.h"

DSUArray::DSUArray(int n) : _component_id(n) {
    std::iota(_component_id.begin(), _component_id.end(), 0);
}

int DSUArray::Find(int x) {
    return _component_id[x];
}

void DSUArray::UnionSet(int x, int y) {
    int idX = _component_id[x];
    int idY = _component_id[y];
    if (idX == idY) return;
    
    for (size_t i = 0; i < _component_id.size(); ++i) {
        if (_component_id[i] == idX) {
            _component_id[i] = idY;
        }
    }
}

bool DSUArray::IsConnected(int x, int y) {
    return _component_id[x] == _component_id[y];
}
