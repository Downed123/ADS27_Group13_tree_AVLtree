#include <algorithm>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <random>
#include <string_view>
#include <vector>

#include "../include/AVLTree.hpp"
#include "../metrics/ADS_metrics.hpp"

namespace
{

    enum class Workload
    {
        Sorted,
        Reverse,
        Random,
        ZigZag
    };

    constexpr std::string_view workloadName(Workload w) noexcept
    {
        switch (w)
        {
        case Workload::Sorted:
            return "sorted";
        case Workload::Reverse:
            return "reverse";
        case Workload::Random:
            return "random";
        case Workload::ZigZag:
            return "zigzag";
        }
        return "unknown";
    }

    // Generates N distinct even keys: 0, 2, 4, ..., 2*(n - 1).
    // Leaving odd integers unused gives us guaranteed-miss lookup keys
    // distributed across the exact same value range.
    std::vector<int> generateInsertKeys(Workload w, size_t n, uint32_t seed)
    {
        std::vector<int> keys;
        keys.reserve(n);

        switch (w)
        {
        case Workload::Sorted:
            for (size_t i = 0; i < n; ++i)
                keys.push_back(static_cast<int>(2 * i));
            break;

        case Workload::Reverse:
            for (size_t i = n; i > 0; --i)
                keys.push_back(static_cast<int>(2 * (i - 1)));
            break;

        case Workload::Random:
        {
            for (size_t i = 0; i < n; ++i)
                keys.push_back(static_cast<int>(2 * i));
            std::mt19937 rng(seed);
            std::shuffle(keys.begin(), keys.end(), rng);
            break;
        }

        case Workload::ZigZag:
        {
            size_t low = 0;
            size_t high = n - 1;
            while (low <= high)
            {
                keys.push_back(static_cast<int>(2 * low));
                if (low < high)
                    keys.push_back(static_cast<int>(2 * high));
                ++low;
                if (high == 0)
                    break;
                --high;
            }
            break;
        }
        }

        return keys;
    }

    // Shuffled copy of existing even keys for successful lookups.
    std::vector<int> generateHitQueries(size_t n, uint32_t seed)
    {
        std::vector<int> queries(n);
        for (size_t i = 0; i < n; ++i)
            queries[i] = static_cast<int>(2 * i);

        std::mt19937 rng(seed);
        std::shuffle(queries.begin(), queries.end(), rng);
        return queries;
    }

    // Shuffled odd keys (1, 3, ..., 2*n - 1) for unsuccessful lookups.
    std::vector<int> generateMissQueries(size_t n, uint32_t seed)
    {
        std::vector<int> queries(n);
        for (size_t i = 0; i < n; ++i)
            queries[i] = static_cast<int>(2 * i + 1);

        std::mt19937 rng(seed);
        std::shuffle(queries.begin(), queries.end(), rng);
        return queries;
    }

    void printCsvRow(std::string_view workload,
                     size_t n,
                     int trial,
                     std::string_view phase,
                     const heritage::TreeMetrics &m,
                     double batch_us)
    {
        std::cout << workload << ','
                  << n << ','
                  << trial << ','
                  << phase << ','
                  << m.key_compares << ','
                  << m.rotations << ','
                  << m.max_depth << ','
                  << m.node_allocs << ','
                  << m.peak_aux_bytes << ','
                  << std::fixed << std::setprecision(2)
                  << m.elapsed_us << ','
                  << batch_us << '\n';
    }

} // namespace

int main()
{
    constexpr uint32_t kSeedInsert = 42u;
    constexpr uint32_t kSeedHits = 1337u;
    constexpr uint32_t kSeedMisses = 9001u;

    constexpr int kWarmupTrials = 1;
    constexpr int kMeasuredTrials = 5;

    const std::vector<size_t> sizes = {
        1024, 2048, 4096, 8192, 16384, 32768,
        65536, 131072, 262144, 524288, 1048576};

    const std::vector<Workload> workloads = {
        Workload::Sorted,
        Workload::Reverse,
        Workload::Random,
        Workload::ZigZag};

    // Write CSV header to stdout
    std::cout << "workload,n,trial,phase,key_compares,rotations,"
              << "max_depth,node_allocs,peak_aux_bytes,elapsed_us,batch_us\n";

    // Accumulates lookup results so -O2 cannot optimize away find() calls
    uint64_t checksum = 0;

    for (size_t n : sizes)
    {
        const std::vector<int> hitQueries = generateHitQueries(n, kSeedHits);
        const std::vector<int> missQueries = generateMissQueries(n, kSeedMisses);

        for (Workload w : workloads)
        {
            const std::vector<int> insertKeys = generateInsertKeys(w, n, kSeedInsert);
            std::cerr << "Running workload=" << workloadName(w)
                      << " n=" << n << "...\n";

            for (int t = 0; t < kWarmupTrials + kMeasuredTrials; ++t)
            {
                const bool isMeasured = (t >= kWarmupTrials);
                const int trialIndex = t - kWarmupTrials + 1;

                AVLTree tree;
                heritage::TreeMetrics insertMetrics{};
                heritage::TreeMetrics hitMetrics{};
                heritage::TreeMetrics missMetrics{};

                // Phase 1: N insertions
                double insertBatchUs = 0.0;
                {
                    heritage::ScopedTimer timer(insertBatchUs);
                    for (size_t i = 0; i < n; ++i)
                    {
                        tree.insert(insertKeys[i], static_cast<int>(i), insertMetrics);
                    }
                }

                // Phase 2: N successful lookups
                double hitBatchUs = 0.0;
                int out = 0;
                {
                    heritage::ScopedTimer timer(hitBatchUs);
                    for (size_t i = 0; i < n; ++i)
                    {
                        if (tree.find(hitQueries[i], out, hitMetrics))
                        {
                            checksum += static_cast<uint64_t>(out);
                        }
                    }
                }

                // Phase 3: N unsuccessful lookups
                double missBatchUs = 0.0;
                {
                    heritage::ScopedTimer timer(missBatchUs);
                    for (size_t i = 0; i < n; ++i)
                    {
                        if (!tree.find(missQueries[i], out, missMetrics))
                        {
                            ++checksum;
                        }
                    }
                }

                if (isMeasured)
                {
                    printCsvRow(workloadName(w), n, trialIndex, "insert", insertMetrics, insertBatchUs);
                    printCsvRow(workloadName(w), n, trialIndex, "find_hit", hitMetrics, hitBatchUs);
                    printCsvRow(workloadName(w), n, trialIndex, "find_miss", missMetrics, missBatchUs);
                }
            }
        }
    }

    // Print checksum to stderr so stdout stays pure CSV
    std::cerr << "Done. Checksum=" << checksum << '\n';
    return 0;
}