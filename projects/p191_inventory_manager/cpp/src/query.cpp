#include "app.hpp"

namespace app {

static std::string record_line(const Sku &sku) {
    std::string line = "SKU " + sku.name;
    line += " onhand=" + std::to_string(sku.on_hand);
    line += " avg_cost=" + std::to_string(sku.avg_cost);
    line += " sold=" + std::to_string(sku.sold);
    line += " revenue=" + std::to_string(sku.revenue);
    line += " stockouts=" + std::to_string(sku.stockouts);
    line += " demand=" + std::to_string(sku.demand);
    return line;
}

std::string cmd_query(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return ERR_ARGS;
    }
    if (!valid_sku(tokens[1])) {
        return ERR_SKU;
    }
    if (!state.ready) {
        return ERR_STATE;
    }
    Sku *sku = find_sku(state, tokens[1]);
    if (sku == nullptr) {
        return ERR_NOENT;
    }
    return record_line(*sku);
}

}  // namespace app
