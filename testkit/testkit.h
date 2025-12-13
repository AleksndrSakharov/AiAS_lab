#ifndef TESTKIT_FIXED_H
#define TESTKIT_FIXED_H

#include "../include/Graph.h"
#include "../include/Kruskal.h"
#include <chrono>
#include <filesystem>
#include <fstream>
#include <random>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

struct AlgorithmTiming {
    double array_seconds;
    double tree_seconds;
    weight array_weight;
    weight tree_weight;
};

Graph GenerateGraph(int n, int m, int min_weight, int max_weight, bool force_connected, int max_edges_override = -1);
AlgorithmTiming RunSingleExperiment(int n, int m, int min_weight, int max_weight, bool force_connected = true, int max_edges_override = -1);

class TestKit 
{
public:   
    int _step;
    int _power_of_vertex_set;
    int _power_of_edges_set;
    int _min_weight;
    int _max_weight;
    int _type;
    bool _ensure_connected;
    int _max_edges_override;

    std::vector<Graph> _test_set;

        TestKit(int power_of_vertex_set, int power_of_edges_set,
            int step, int min_weight, int max_weight, int type, bool ensure_connected = true, int max_edges_override = -1);

    virtual void GenerateAndRunTests(const std::string& name_of_test) = 0;
    int CalcEdgesCount(int num_of_edges) const;
    virtual ~TestKit() = default;
};


class VertexTestKit : public TestKit 
{
public:
    VertexTestKit(int power_of_vertex_set, int power_of_edges_set,
                  int step, int min_weight, int max_weight, int type, bool ensure_connected = true, int max_edges_override = -1)
        : TestKit(power_of_vertex_set, power_of_edges_set, step, min_weight, max_weight, type, ensure_connected, max_edges_override) {}

    void GenerateAndRunTests(const std::string& name_of_test) override;
};


class EdgesTestKit : public TestKit 
{
public:
    EdgesTestKit(int power_of_vertex_set, int power_of_edges_set,
                 int step, int min_weight, int max_weight, int type, bool ensure_connected = true, int max_edges_override = -1)
        : TestKit(power_of_vertex_set, power_of_edges_set, step, min_weight, max_weight, type, ensure_connected, max_edges_override) {}

    void GenerateAndRunTests(const std::string& name_of_test) override;
};

class WeightTestKit : public TestKit 
{
public:
    WeightTestKit(int power_of_vertex_set, int power_of_edges_set,
                  int step, int min_weight, int max_weight, int type, bool ensure_connected = true, int max_edges_override = -1)
        : TestKit(power_of_vertex_set, power_of_edges_set, step, min_weight, max_weight, type, ensure_connected, max_edges_override) {}

    void GenerateAndRunTests(const std::string& name_of_test) override;
};


class TestKitFactory {
public:
    enum class TestType {
        VERTEX,
        EDGES,
        WEIGHT
    };

    void GenerateAndRunTests(TestType test_of, int power_of_vertex_set,
                          int power_of_edges_set, int step, int min_weight,
                          int max_weight, int type, bool ensure_connected = true, int max_edges_override = -1);
};


#endif
