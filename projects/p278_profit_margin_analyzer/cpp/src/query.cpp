#include "app.hpp"

#include <algorithm>

namespace {

bool compare_pid(const Product &left, const Product &right) {
    return left.pid < right.pid;
}

}  // namespace

std::vector<Product> select_products(const Store &store, const std::string &category) {
    std::vector<Product> items = store.values();
    if (!category.empty()) {
        std::vector<Product> filtered;
        for (const Product &item : items) {
            if (item.category == category) {
                filtered.push_back(item);
            }
        }
        items = filtered;
    }
    std::sort(items.begin(), items.end(), compare_pid);
    return items;
}

std::string format_item(const Product &product) {
    return "ITEM " + product.pid + " " + product.name + " " +
           std::to_string(product.revenue) + " " + std::to_string(product.cost) + " " +
           std::to_string(product.profit()) + " " + std::to_string(product.margin()) + " " +
           product.category;
}

std::vector<std::string> list_products(const Store &store, const std::string &category) {
    std::vector<Product> items = select_products(store, category);
    std::vector<std::string> lines;
    lines.push_back("OK LIST " + std::to_string(items.size()));
    for (const Product &product : items) {
        lines.push_back(format_item(product));
    }
    return lines;
}
