#include "testkit/testkit.h"
#include <filesystem>
#include <iostream>
#include <string>

namespace {
void PrintUsage() {
    std::cout << "Usage:\n"
              << "  ./AlgorithmComparison                  # run all assignment batches\n"
              << "  ./AlgorithmComparison batch [--allow-disconnected] [--max-edges N]\n"
              << "  ./AlgorithmComparison single n m q r [--allow-disconnected] [--max-edges N]\n"
              << "    n - number of vertices\n"
              << "    m - number of edges\n"
              << "    q - minimum edge weight\n"
              << "    r - maximum edge weight\n"
              << "    --max-edges N clamps edges per generated graph (helps avoid OOM for dense cases)\n";
}

void RunAllBatches(bool ensure_connected, int max_edges_override) {
    TestKitFactory vertex_test_3_1_ab;
    vertex_test_3_1_ab.GenerateAndRunTests(TestKitFactory::TestType::VERTEX, 1, 0, 100, 1, 1'000'000, 0, ensure_connected, max_edges_override);
    vertex_test_3_1_ab.GenerateAndRunTests(TestKitFactory::TestType::VERTEX, 1, 0, 100, 1, 1'000'000, 1, ensure_connected, max_edges_override);

    TestKitFactory vertex_test_3_2_ab;
    vertex_test_3_2_ab.GenerateAndRunTests(TestKitFactory::TestType::VERTEX, 101, 0, 100, 1, 1'000'000, 2, ensure_connected, max_edges_override);
    vertex_test_3_2_ab.GenerateAndRunTests(TestKitFactory::TestType::VERTEX, 101, 0, 100, 1, 1'000'000, 3, ensure_connected, max_edges_override);

    TestKitFactory edges_test_3_3;
    edges_test_3_3.GenerateAndRunTests(TestKitFactory::TestType::EDGES, 10'001, 0, 100'000, 1, 1'000'000, 0, ensure_connected, max_edges_override);

    TestKitFactory weight_test_3_4_ab;
    weight_test_3_4_ab.GenerateAndRunTests(TestKitFactory::TestType::WEIGHT, 10'001, 0, 1, 1, 200, 1, ensure_connected, max_edges_override);
    weight_test_3_4_ab.GenerateAndRunTests(TestKitFactory::TestType::WEIGHT, 10'001, 0, 1, 1, 200, 2, ensure_connected, max_edges_override);
}
} // namespace

int main(int argc, char* argv[]) {
    std::cout << "Current path: " << std::filesystem::current_path() << std::endl;

    bool ensure_connected = true;
    int max_edges_override = -1;

    auto parse_common_flags = [&](int start_idx) {
        for (int i = start_idx; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--allow-disconnected") {
                ensure_connected = false;
            } else if (arg.rfind("--max-edges=", 0) == 0) {
                max_edges_override = std::stoi(arg.substr(12));
            } else if (arg == "--max-edges" && i + 1 < argc) {
                max_edges_override = std::stoi(argv[++i]);
            }
        }
    };

    if (argc == 1) {
        RunAllBatches(ensure_connected, max_edges_override);
        return 0;
    }

    std::string mode = argv[1];

    if (mode == "batch") {
        parse_common_flags(2);
        RunAllBatches(ensure_connected, max_edges_override);
        return 0;
    }

    if (mode == "single") {
        if (argc < 6) {
            PrintUsage();
            return 1;
        }

        int n = std::stoi(argv[2]);
        int m = std::stoi(argv[3]);
        int q = std::stoi(argv[4]);
        int r = std::stoi(argv[5]);

        parse_common_flags(6);

        AlgorithmTiming t = RunSingleExperiment(n, m, q, r, ensure_connected, max_edges_override);
        std::cout << "Array (Kruskal + array DSU): " << t.array_seconds << " s, total weight: " << t.array_weight << "\n";
        std::cout << "Tree  (Kruskal + tree DSU):  " << t.tree_seconds << " s, total weight: " << t.tree_weight << "\n";
        return 0;
    }

    PrintUsage();
    return 1;
}
