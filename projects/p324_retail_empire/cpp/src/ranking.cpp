#include "app.hpp"

bool productComesFirst(const Product *left, const Product *right) {
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    if (left->sold != right->sold) {
        return left->sold > right->sold;
    }
    return left->sku < right->sku;
}

std::vector<std::string> rankProducts(const std::vector<const Product *> &products,
                                      int limit) {
    std::vector<const Product *> ordered = products;
    std::stable_sort(ordered.begin(), ordered.end(), productComesFirst);
    if (limit > 0 && static_cast<std::size_t>(limit) < ordered.size()) {
        ordered.resize(static_cast<std::size_t>(limit));
    }
    std::vector<std::string> lines;
    if (ordered.empty()) {
        lines.push_back("RANK EMPTY");
        return lines;
    }
    for (std::size_t i = 0; i < ordered.size(); i += 1) {
        char buffer[160];
        std::snprintf(buffer, sizeof(buffer), "RANK %d %d %s %lld %d",
                      static_cast<int>(i + 1), ordered[i]->sku,
                      ordered[i]->name.c_str(), ordered[i]->revenue,
                      ordered[i]->sold);
        lines.push_back(std::string(buffer));
    }
    return lines;
}

const Product *leader(const std::vector<const Product *> &products) {
    if (products.empty()) {
        return NULL;
    }
    const Product *best = products[0];
    for (std::size_t i = 1; i < products.size(); i += 1) {
        const Product *product = products[i];
        if (product->revenue > best->revenue) {
            best = product;
        } else if (product->revenue == best->revenue && product->sku < best->sku) {
            best = product;
        }
    }
    return best;
}
