#include "app.hpp"

std::string sku_line(const Sku &sku) {
    long long profit = sku.revenue - sku.cogs;
    std::string line = "SKU " + sku.id;
    line += " qty=" + std::to_string(sku.qty);
    line += " cost=" + std::to_string(sku.cost);
    line += " price=" + std::to_string(sku.price);
    line += " sold=" + std::to_string(sku.sold);
    line += " revenue=" + std::to_string(sku.revenue);
    line += " profit=" + std::to_string(profit);
    return line;
}

std::string state_line(const GameState &state, long long used) {
    std::string status = "OK";
    if (state.cash < 0) {
        status = "BANKRUPT";
    }
    std::string line = "STATE day=" + std::to_string(state.day);
    line += " cash=" + std::to_string(state.cash);
    line += " capacity=" + std::to_string(state.capacity);
    line += " used=" + std::to_string(used);
    line += " rep=" + std::to_string(state.reputation);
    line += " staff=" + std::to_string(staff_count(state));
    line += " status=" + status;
    return line;
}

std::vector<std::string> state_report(const GameState &state) {
    std::vector<std::string> lines;
    lines.push_back(state_line(state, used_capacity(state)));
    return lines;
}

std::vector<std::string> sku_list(const GameState &state) {
    std::vector<std::string> lines;
    lines.push_back("LIST " + std::to_string(state.skus.size()));
    for (std::map<std::string, Sku>::const_iterator it = state.skus.begin(); it != state.skus.end(); ++it) {
        lines.push_back(sku_line(it->second));
    }
    return lines;
}

bool query_sku(const GameState &state, const std::string &sku_id, std::string &out) {
    std::map<std::string, Sku>::const_iterator it = state.skus.find(sku_id);
    if (it == state.skus.end()) {
        return false;
    }
    out = sku_line(it->second);
    return true;
}
