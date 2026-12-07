#include "app.hpp"

Aggregate summarize(State &state) {
    Aggregate agg;
    agg.count = 0;
    agg.total = 0;
    agg.mean = 0;
    agg.median = 0;
    agg.largest = 0;
    agg.smallest = 0;
    agg.outliers = 0;
    std::vector<long long> sizes;
    for (std::size_t i = 0; i < state.folders.size(); i += 1) {
        sizes.push_back(state.folders[i].size);
    }
    agg.count = static_cast<long long>(sizes.size());
    if (agg.count == 0) {
        return agg;
    }
    for (std::size_t i = 0; i < sizes.size(); i += 1) {
        agg.total += sizes[i];
    }
    agg.mean = agg.total / agg.count;
    std::stable_sort(sizes.begin(), sizes.end());
    if (sizes.size() % 2 == 1) {
        agg.median = sizes[sizes.size() / 2];
    } else {
        agg.median = (sizes[sizes.size() / 2 - 1] + sizes[sizes.size() / 2]) / 2;
    }
    agg.largest = sizes[sizes.size() - 1];
    agg.smallest = sizes[0];
    for (std::size_t i = 0; i < sizes.size(); i += 1) {
        if (sizes[i] > agg.mean * 2) {
            agg.outliers += 1;
        }
    }
    return agg;
}

std::vector<std::string> format_agg(State &state) {
    Aggregate agg = summarize(state);
    std::string line = "OK";
    line += " " + std::to_string(agg.count);
    line += " " + std::to_string(agg.total);
    line += " " + std::to_string(agg.mean);
    line += " " + std::to_string(agg.median);
    line += " " + std::to_string(agg.largest);
    line += " " + std::to_string(agg.smallest);
    line += " " + std::to_string(agg.outliers);
    return std::vector<std::string>{line};
}
