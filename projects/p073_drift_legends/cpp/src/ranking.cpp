#include "app.hpp"

static bool better(const Run &left, const Run &right) {
    if (left.score != right.score) {
        return left.score > right.score;
    }
    return left.runId < right.runId;
}

std::vector<Run> rankRuns(const std::vector<Run> &runs, int limit) {
    std::vector<Run> ordered = runs;
    std::size_t index = 1;
    while (index < ordered.size()) {
        Run current = ordered[index];
        long long pos = static_cast<long long>(index) - 1;
        while (pos >= 0 && better(current, ordered[static_cast<std::size_t>(pos)])) {
            ordered[static_cast<std::size_t>(pos) + 1] = ordered[static_cast<std::size_t>(pos)];
            pos -= 1;
        }
        ordered[static_cast<std::size_t>(pos + 1)] = current;
        index += 1;
    }
    int shown = limit;
    if (shown > static_cast<int>(ordered.size())) {
        shown = static_cast<int>(ordered.size());
    }
    ordered.resize(static_cast<std::size_t>(shown));
    return ordered;
}

std::vector<std::string> formatRank(const std::vector<Run> &entries) {
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(entries.size()));
    for (std::size_t i = 0; i < entries.size(); ++i) {
        std::string line = std::to_string(i + 1) + " " + std::to_string(entries[i].runId);
        line += " " + std::to_string(entries[i].score);
        line += " " + entries[i].car + " " + entries[i].track;
        lines.push_back(line);
    }
    return lines;
}
