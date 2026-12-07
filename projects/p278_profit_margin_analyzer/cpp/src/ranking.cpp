#include "app.hpp"

#include <algorithm>

namespace {

bool compare_rank(const Product &left, const Product &right) {
    if (left.margin() != right.margin()) {
        return left.margin() > right.margin();
    }
    if (left.profit() != right.profit()) {
        return left.profit() > right.profit();
    }
    return left.pid < right.pid;
}

}  // namespace

std::vector<Product> order_products(const Store &store, const std::string &category) {
    std::vector<Product> items = select_products(store, category);
    std::sort(items.begin(), items.end(), compare_rank);
    return items;
}

std::vector<Product> rank_products(const Store &store, const std::string &category, long long limit) {
    std::vector<Product> ordered = order_products(store, category);
    std::size_t wanted = static_cast<std::size_t>(limit);
    if (wanted > ordered.size()) {
        wanted = ordered.size();
    }
    std::vector<Product> selected;
    for (std::size_t index = 0; index < wanted; index += 1) {
        selected.push_back(ordered[index]);
    }
    return selected;
}

std::vector<std::string> rank_lines(const Store &store, const std::string &category, long long limit) {
    std::vector<Product> selected = rank_products(store, category, limit);
    std::vector<std::string> lines;
    lines.push_back("OK RANK " + std::to_string(selected.size()));
    long long position = 0;
    for (const Product &item : selected) {
        position += 1;
        lines.push_back("RANK " + std::to_string(position) + " " + item.pid + " " +
                        std::to_string(item.margin()) + " " + std::to_string(item.profit()));
    }
    return lines;
}
