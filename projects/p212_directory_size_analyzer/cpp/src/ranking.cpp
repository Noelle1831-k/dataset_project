#include "app.hpp"

bool rank_before(const Dir &left, const Dir &right) {
    if (left.size != right.size) {
        return left.size > right.size;
    }
    if (left.name != right.name) {
        return left.name < right.name;
    }
    return left.id < right.id;
}

std::vector<Dir> top_k(const Store &store, long long k) {
    std::vector<Dir> rows = store_snapshot(store);
    std::sort(rows.begin(), rows.end(), rank_before);
    long long limit = k;
    if (limit > static_cast<long long>(rows.size())) {
        limit = static_cast<long long>(rows.size());
    }
    std::vector<Dir> selected;
    long long index = 0;
    while (index < limit) {
        selected.push_back(rows[static_cast<size_t>(index)]);
        index += 1;
    }
    return selected;
}

std::vector<std::string> render_ranked(const std::vector<Dir> &records) {
    std::vector<std::string> lines;
    long long position = 1;
    for (size_t index = 0; index < records.size(); index += 1) {
        const Dir &record = records[index];
        std::string line = "RANK " + std::to_string(position) + " " + std::to_string(record.id) + " ";
        line += record.name + " " + std::to_string(record.size);
        lines.push_back(line);
        position += 1;
    }
    return lines;
}
