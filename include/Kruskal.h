#ifndef KRUSKAL_H
#define KRUSKAL_H
#pragma once
#include "Graph.h"
#include "DSUArray.h"
#include "DSUTree.h"
#include <algorithm>
#include <vector>

std::pair<weight, std::vector<std::pair<int, int>>> KruskalArrayMst(const Graph& graph);
std::pair<weight, std::vector<std::pair<int, int>>> KruskalTreeMst(const Graph& graph);

#endif