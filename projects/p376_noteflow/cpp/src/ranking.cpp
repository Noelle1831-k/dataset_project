#include "app.hpp"

int flow_score(const Note &note, int node_degree) {
    int priority = note.priority;
    return priority * 3 + node_degree * 5;
}

void sort_flow(std::vector<FlowItem> &items) {
    std::sort(items.begin(), items.end(), [](const FlowItem &left,
                                             const FlowItem &right) {
        if (left.depth != right.depth) {
            return left.depth < right.depth;
        }
        if (left.score != right.score) {
            return left.score > right.score;
        }
        return left.id < right.id;
    });
}

std::pair<std::string, int> pick_hub(
    const std::vector<std::pair<std::string, int>> &pairs) {
    std::string best_id = "-";
    int best_degree = 0;
    bool have_best = false;
    for (const auto &pair : pairs) {
        if (!have_best || pair.second > best_degree) {
            best_id = pair.first;
            best_degree = pair.second;
            have_best = true;
        } else if (pair.second == best_degree && pair.first < best_id) {
            best_id = pair.first;
        }
    }
    return std::make_pair(best_id, best_degree);
}

std::vector<std::string> sort_ids(const std::vector<std::string> &ids) {
    std::vector<std::string> ordered = ids;
    std::sort(ordered.begin(), ordered.end());
    return ordered;
}
