#include "common.hpp"

namespace engine {

std::string score_line(const Challenge &challenge) {
    return "SCORE id=" + challenge.cid + " status=" + challenge.status +
           " score=" + std::to_string(challenge.score) +
           " weight=" + std::to_string(weight_of(challenge)) +
           " weighted=" + std::to_string(weighted_of(challenge)) +
           " progress=" + std::to_string(progress_of(challenge)) +
           " stars=" + std::to_string(stars_for(challenge));
}

std::vector<std::string> query_lines(const std::vector<Challenge> &rows) {
    std::vector<std::string> lines;
    lines.push_back("QUERY count=" + std::to_string(rows.size()));
    for (std::size_t index = 0; index < rows.size(); ++index) {
        const Challenge &challenge = rows[index];
        lines.push_back("RANK " + std::to_string(index + 1) + " id=" + challenge.cid +
                        " weighted=" + std::to_string(weighted_of(challenge)) +
                        " score=" + std::to_string(challenge.score) +
                        " status=" + challenge.status);
    }
    return lines;
}

std::string stats_line(const Registry &registry) {
    std::vector<Challenge> items = registry.all();
    std::vector<int> values;
    i64 sum = 0;
    for (const Challenge &item : items) {
        values.push_back(weighted_of(item));
        sum += weighted_of(item);
    }
    std::sort(values.begin(), values.end());
    const int total = static_cast<int>(values.size());
    const int mean = total == 0 ? 0 : static_cast<int>(sum / total);
    int median = 0;
    int p90 = 0;
    std::string best = "none";
    if (total > 0) {
        const int middle = total / 2;
        median = total % 2 == 1 ? values[static_cast<std::size_t>(middle)]
                                : (values[static_cast<std::size_t>(middle - 1)] +
                                   values[static_cast<std::size_t>(middle)]) / 2;
        const int rank = (9 * total + 9) / 10;
        p90 = values[static_cast<std::size_t>(rank - 1)];
        const Challenge *winner = &items[0];
        for (const Challenge &item : items) {
            const bool better = weighted_of(item) > weighted_of(*winner) ||
                (weighted_of(item) == weighted_of(*winner) &&
                 (item.moves < winner->moves ||
                  (item.moves == winner->moves && item.cid < winner->cid)));
            if (better) winner = &item;
        }
        best = winner->cid;
    }
    return "STATS total=" + std::to_string(total) +
           " active=" + std::to_string(registry.count_status("active")) +
           " completed=" + std::to_string(registry.count_status("completed")) +
           " failed=" + std::to_string(registry.count_status("failed")) +
           " mean=" + std::to_string(mean) + " median=" + std::to_string(median) +
           " p90=" + std::to_string(p90) + " best=" + best;
}

}  // namespace engine
