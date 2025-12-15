#include "testkit.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <memory>
#include <random>
#include <stdexcept>

namespace {

long long ClampEdgesCount(long long desired, int n, int max_edges_override) {
    const long long max_possible = 1LL * n * (n - 1) / 2;
    long long target = std::min(desired, max_possible);
    if (max_edges_override > 0) {
        target = std::min(target, static_cast<long long>(max_edges_override));
    }
    return target < 0 ? 0 : target;
}

Graph BuildGraph(int n, int m, int min_weight, int max_weight, bool force_connected, int max_edges_override) {
    if (n < 0 || m < 0) {
        throw std::invalid_argument("n and m must be non-negative");
    }
    if (min_weight > max_weight) {
        std::swap(min_weight, max_weight);
    }

    const int clamped_edges = static_cast<int>(ClampEdgesCount(m, n, max_edges_override));
    Graph g(n);

    if (n == 0) {
        return g;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> vertex_dist(0, n - 1);
    std::uniform_int_distribution<int> weight_dist(min_weight, max_weight);

    const int target_edges = force_connected ? std::max(clamped_edges, n - 1) : clamped_edges;

    if (force_connected) {
        // Build a random spanning tree to guarantee connectivity.
        for (int v = 1; v < n && g.EdgeCount() < target_edges; ++v) {
            std::uniform_int_distribution<int> parent_dist(0, v - 1);
            int u = parent_dist(gen);
            g.AddEdge(v, u, weight_dist(gen));
        }
    }

    const int max_attempts = std::max(target_edges * 10, 10);
    int attempts = 0;
    while (g.EdgeCount() < target_edges && attempts < max_attempts) {
        int v = vertex_dist(gen);
        int u = vertex_dist(gen);
        if (v == u) {
            ++attempts;
            continue;
        }
        g.AddEdge(v, u, weight_dist(gen));
        ++attempts;
    }

    return g;
}

long long ToNanoseconds(const std::chrono::steady_clock::time_point& start,
                        const std::chrono::steady_clock::time_point& finish) {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(finish - start).count();
}

static void WriteRow(std::ofstream& out, int n, int m, long long duration_ns, double ratio, int parameter) {
    out << n << ' ' << m << ' ' << duration_ns << ' ' << ratio << ' ' << parameter << "\n";
}

} // namespace

Graph GenerateGraph(int n, int m, int min_weight, int max_weight, bool force_connected, int max_edges_override) {
    return BuildGraph(n, m, min_weight, max_weight, force_connected, max_edges_override);
}

AlgorithmTiming RunSingleExperiment(int n, int m, int min_weight, int max_weight, bool force_connected, int max_edges_override) {
    Graph g = BuildGraph(n, m, min_weight, max_weight, force_connected, max_edges_override);

    auto start_array = std::chrono::steady_clock::now();
    auto array_result = KruskalArrayMst(g);
    auto finish_array = std::chrono::steady_clock::now();

    auto start_tree = std::chrono::steady_clock::now();
    auto tree_result = KruskalTreeMst(g);
    auto finish_tree = std::chrono::steady_clock::now();

    AlgorithmTiming timing{};
    timing.array_seconds = std::chrono::duration<double>(finish_array - start_array).count();
    timing.tree_seconds = std::chrono::duration<double>(finish_tree - start_tree).count();
    timing.array_weight = array_result.first;
    timing.tree_weight = tree_result.first;
    return timing;
}

TestKit::TestKit(int power_of_vertex_set, int power_of_edges_set, int step, int min_weight, int max_weight, int type, bool ensure_connected, int max_edges_override)
    : _step(step),
      _power_of_vertex_set(power_of_vertex_set),
      _power_of_edges_set(power_of_edges_set),
      _min_weight(min_weight),
      _max_weight(max_weight),
      _type(type),
      _ensure_connected(ensure_connected),
      _max_edges_override(max_edges_override) {}

int TestKit::CalcEdgesCount(int n) const {
    long long edges = 0;
    switch (_type) {
    case 0: // ~n^2 / 10
        edges = 1LL * n * n / 10;
        break;
    case 1: // complete graph
        edges = 1LL * n * (n - 1) / 2;
        break;
    case 2: // ~1000 * n
        edges = 1000LL * n;
        break;
    case 3: // ~100 * n
        edges = 100LL * n;
        break;
    default:
        edges = n - 1;
        break;
    }
    return static_cast<int>(ClampEdgesCount(edges, n, _max_edges_override));
}

void VertexTestKit::GenerateAndRunTests(const std::string& name_of_test) {
    std::filesystem::create_directories("results");
    std::ofstream array_out("results/" + name_of_test + "_Array.txt", std::ios::trunc);
    std::ofstream tree_out("results/" + name_of_test + "_Tree.txt", std::ios::trunc);
    if (!array_out || !tree_out) {
        throw std::runtime_error("Failed to open results files for vertex tests");
    }

    array_out << "n m duration_ns ratio parameter\n";
    tree_out << "n m duration_ns ratio parameter\n";

    const int max_vertices = 10001;
    for (int n = _power_of_vertex_set; n <= max_vertices; n += _step) {
        const int edges = CalcEdgesCount(n);
        Graph g = BuildGraph(n, edges, _min_weight, _max_weight, _ensure_connected, _max_edges_override);

        std::cout << "[VertexTest] n=" << n << " edges=" << g.EdgeCount() << std::endl;

        auto start_array = std::chrono::steady_clock::now();
        auto array_result = KruskalArrayMst(g);
        auto finish_array = std::chrono::steady_clock::now();

        auto start_tree = std::chrono::steady_clock::now();
        auto tree_result = KruskalTreeMst(g);
        auto finish_tree = std::chrono::steady_clock::now();

        const long long array_ns = ToNanoseconds(start_array, finish_array);
        const long long tree_ns = ToNanoseconds(start_tree, finish_tree);

        const double m_val = static_cast<double>(g.EdgeCount());
        const double log_m = std::log2(std::max(2.0, m_val));
        const double array_work = m_val * log_m + static_cast<double>(n) * m_val; // O(m log m + n*m)
        const double tree_work = m_val * log_m;                                   // O(m log m)
        const double array_ratio = (array_ns > 0) ? array_work / static_cast<double>(array_ns) : 0.0;
        const double tree_ratio = (tree_ns > 0) ? tree_work / static_cast<double>(tree_ns) : 0.0;

        WriteRow(array_out, n, g.EdgeCount(), array_ns, array_ratio, n);
        WriteRow(tree_out, n, g.EdgeCount(), tree_ns, tree_ratio, n);
    }
}

void EdgesTestKit::GenerateAndRunTests(const std::string& name_of_test) {
    std::filesystem::create_directories("results");
    std::ofstream array_out("results/" + name_of_test + "_Array.txt", std::ios::trunc);
    std::ofstream tree_out("results/" + name_of_test + "_Tree.txt", std::ios::trunc);
    if (!array_out || !tree_out) {
        throw std::runtime_error("Failed to open results files for edges tests");
    }

    array_out << "n m duration_ns ratio parameter\n";
    tree_out << "n m duration_ns ratio parameter\n";

    const int n = _power_of_vertex_set;
    const long long max_edges = 10000000LL;
    for (long long m = _power_of_edges_set; m <= max_edges; m += _step) {
        Graph g = BuildGraph(n, static_cast<int>(m), _min_weight, _max_weight, _ensure_connected, _max_edges_override);

        std::cout << "[EdgesTest] n=" << n << " edges=" << g.EdgeCount() << std::endl;

        auto start_array = std::chrono::steady_clock::now();
        auto array_result = KruskalArrayMst(g);
        auto finish_array = std::chrono::steady_clock::now();

        auto start_tree = std::chrono::steady_clock::now();
        auto tree_result = KruskalTreeMst(g);
        auto finish_tree = std::chrono::steady_clock::now();

        const long long array_ns = ToNanoseconds(start_array, finish_array);
        const long long tree_ns = ToNanoseconds(start_tree, finish_tree);

        const double m_val = static_cast<double>(g.EdgeCount());
        const double log_m = std::log2(std::max(2.0, m_val));
        const double array_work = m_val * log_m + static_cast<double>(n) * m_val; // O(m log m + n*m)
        const double tree_work = m_val * log_m;                                   // O(m log m)
        const double array_ratio = (array_ns > 0) ? array_work / static_cast<double>(array_ns) : 0.0;
        const double tree_ratio = (tree_ns > 0) ? tree_work / static_cast<double>(tree_ns) : 0.0;

        WriteRow(array_out, n, g.EdgeCount(), array_ns, array_ratio, g.EdgeCount());
        WriteRow(tree_out, n, g.EdgeCount(), tree_ns, tree_ratio, g.EdgeCount());
    }
}

void WeightTestKit::GenerateAndRunTests(const std::string& name_of_test) {
    std::filesystem::create_directories("results");
    std::ofstream array_out("results/" + name_of_test + "_Array.txt", std::ios::trunc);
    std::ofstream tree_out("results/" + name_of_test + "_Tree.txt", std::ios::trunc);
    if (!array_out || !tree_out) {
        throw std::runtime_error("Failed to open results files for weight tests");
    }

    array_out << "n m duration_ns ratio parameter\n";
    tree_out << "n m duration_ns ratio parameter\n";

    const int n = _power_of_vertex_set;
    const int edges = CalcEdgesCount(n);

    for (int r = _min_weight; r <= _max_weight; r += _step) {
        Graph g = BuildGraph(n, edges, _min_weight, r, _ensure_connected, _max_edges_override);

        std::cout << "[WeightTest] n=" << n << " edges=" << g.EdgeCount() << " max_w=" << r << std::endl;

        auto start_array = std::chrono::steady_clock::now();
        auto array_result = KruskalArrayMst(g);
        auto finish_array = std::chrono::steady_clock::now();

        auto start_tree = std::chrono::steady_clock::now();
        auto tree_result = KruskalTreeMst(g);
        auto finish_tree = std::chrono::steady_clock::now();

        const long long array_ns = ToNanoseconds(start_array, finish_array);
        const long long tree_ns = ToNanoseconds(start_tree, finish_tree);

        const double m_val = static_cast<double>(g.EdgeCount());
        const double log_m = std::log2(std::max(2.0, m_val));
        const double array_work = m_val * log_m + static_cast<double>(n) * m_val; // O(m log m + n*m)
        const double tree_work = m_val * log_m;                                   // O(m log m)
        const double array_ratio = (array_ns > 0) ? array_work / static_cast<double>(array_ns) : 0.0;
        const double tree_ratio = (tree_ns > 0) ? tree_work / static_cast<double>(tree_ns) : 0.0;

        WriteRow(array_out, n, g.EdgeCount(), array_ns, array_ratio, r);
        WriteRow(tree_out, n, g.EdgeCount(), tree_ns, tree_ratio, r);
    }
}

void TestKitFactory::GenerateAndRunTests(TestType test_of, int power_of_vertex_set, int power_of_edges_set, int step,
                                         int min_weight, int max_weight, int type, bool ensure_connected, int max_edges_override) {
    std::unique_ptr<TestKit> kit;
    std::string name;

    switch (test_of) {
    case TestType::VERTEX:
        kit = std::make_unique<VertexTestKit>(power_of_vertex_set, power_of_edges_set, step, min_weight, max_weight, type, ensure_connected, max_edges_override);
        switch (type) {
        case 0: name = "VertexTest_0"; break;
        case 1: name = "VertexTest_1"; break;
        case 2: name = "VertexTest_2"; break;
        case 3: name = "VertexTest_3"; break;
        default: name = "VertexTest"; break;
        }
        break;
    case TestType::EDGES:
        kit = std::make_unique<EdgesTestKit>(power_of_vertex_set, power_of_edges_set, step, min_weight, max_weight, type, ensure_connected, max_edges_override);
        name = "EdgesTest_" + std::to_string(type);
        break;
    case TestType::WEIGHT:
        kit = std::make_unique<WeightTestKit>(power_of_vertex_set, power_of_edges_set, step, min_weight, max_weight, type, ensure_connected, max_edges_override);
        switch (type) {
        case 1: name = "WeightTest_1"; break;
        case 2: name = "WeightTest_2"; break;
        default: name = "WeightTest"; break;
        }
        break;
    default:
        throw std::invalid_argument("Unknown test type");
    }

    kit->GenerateAndRunTests(name);
}
