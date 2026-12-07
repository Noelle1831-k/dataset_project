#include "app.hpp"

std::vector<const Product *> listProducts(const Store &store) {
    std::vector<const Product *> result;
    std::map<int, Product>::const_iterator it = store.products.begin();
    while (it != store.products.end()) {
        result.push_back(&it->second);
        ++it;
    }
    return result;
}

std::vector<const Product *> listCategory(const Store &store,
                                          const std::string &category) {
    std::vector<const Product *> result;
    std::vector<const Product *> all = listProducts(store);
    for (std::size_t i = 0; i < all.size(); i += 1) {
        if (all[i]->category == category) {
            result.push_back(all[i]);
        }
    }
    return result;
}

long long totalUnits(const std::vector<const Product *> &products) {
    long long total = 0;
    for (std::size_t i = 0; i < products.size(); i += 1) {
        total += products[i]->stock;
    }
    return total;
}

int countInStock(const std::vector<const Product *> &products) {
    int count = 0;
    for (std::size_t i = 0; i < products.size(); i += 1) {
        if (products[i]->stock > 0) {
            count += 1;
        }
    }
    return count;
}

long long inventoryValue(const std::vector<const Product *> &products) {
    long long value = 0;
    for (std::size_t i = 0; i < products.size(); i += 1) {
        value += products[i]->cost * static_cast<long long>(products[i]->stock);
    }
    return value;
}

long long cogsFor(const std::vector<const Product *> &products) {
    long long value = 0;
    for (std::size_t i = 0; i < products.size(); i += 1) {
        value += products[i]->cost * static_cast<long long>(products[i]->sold);
    }
    return value;
}

long long averagePrice(const std::vector<const Product *> &products) {
    if (products.empty()) {
        return 0;
    }
    long long total = 0;
    for (std::size_t i = 0; i < products.size(); i += 1) {
        total += products[i]->price;
    }
    return total / static_cast<long long>(products.size());
}

int bestSku(const std::vector<const Product *> &products) {
    if (products.empty()) {
        return -1;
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
    return best->sku;
}
