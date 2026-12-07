#include "app.hpp"

namespace app {

bool compare_rows(const Sku *a, const Sku *b) {
    if (a->revenue != b->revenue) {
        return a->revenue > b->revenue;
    }
    return a->name < b->name;
}

std::vector<const Sku *> order(const State &state) {
    std::vector<const Sku *> rows;
    for (const Sku &sku : state.skus) {
        rows.push_back(&sku);
    }
    std::sort(rows.begin(), rows.end(), compare_rows);
    return rows;
}

std::vector<const Sku *> top_k(const State &state, long long k) {
    std::vector<const Sku *> rows = order(state);
    if (k >= 0 && static_cast<std::size_t>(k) < rows.size()) {
        rows.resize(static_cast<std::size_t>(k));
    }
    return rows;
}

std::string cmd_rank(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return ERR_ARGS;
    }
    long long k = 0;
    if (!int_arg(tokens, 1, k)) {
        return ERR_ARGS;
    }
    if (k < 1) {
        return ERR_RANGE;
    }
    if (!state.ready) {
        return ERR_STATE;
    }
    std::vector<const Sku *> rows = top_k(state, k);
    std::string report = "RANK " + std::to_string(rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i) {
        report += "\n" + std::to_string(i + 1) + " " + rows[i]->name + " " +
                  std::to_string(rows[i]->revenue) + " " + std::to_string(rows[i]->sold);
    }
    return report;
}

}  // namespace app
