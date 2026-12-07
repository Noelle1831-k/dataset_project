#include "app.hpp"

static bool better(const Sku *a, const Sku *b) {
    long long profit_a = a->revenue - a->cogs;
    long long profit_b = b->revenue - b->cogs;
    if (profit_a != profit_b) {
        return profit_a > profit_b;
    }
    if (a->revenue != b->revenue) {
        return a->revenue > b->revenue;
    }
    return a->id < b->id;
}

std::vector<std::string> rank_skus(const GameState &state, long long k) {
    std::vector<const Sku *> rows;
    for (std::map<std::string, Sku>::const_iterator it = state.skus.begin(); it != state.skus.end(); ++it) {
        rows.push_back(&it->second);
    }
    std::sort(rows.begin(), rows.end(), better);
    std::vector<std::string> lines;
    long long limit = k;
    if (limit > static_cast<long long>(rows.size())) {
        limit = static_cast<long long>(rows.size());
    }
    for (long long index = 0; index < limit; ++index) {
        const Sku *sku = rows[static_cast<std::size_t>(index)];
        long long profit = sku->revenue - sku->cogs;
        std::string line = "RANK " + std::to_string(index + 1) + " " + sku->id;
        line += " profit=" + std::to_string(profit);
        line += " revenue=" + std::to_string(sku->revenue);
        line += " sold=" + std::to_string(sku->sold);
        lines.push_back(line);
    }
    return lines;
}
