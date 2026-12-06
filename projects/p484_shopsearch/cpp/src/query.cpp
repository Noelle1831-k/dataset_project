#include "app.hpp"

static std::string lowerText(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = static_cast<char>(result[i] - 'A' + 'a');
        }
    }
    return result;
}

bool inCategory(const Product &product, const std::string &category) {
    return category == "*" || product.category == category;
}

bool isVisible(const Product &product) {
    return product.stock > 0;
}

std::vector<Product *> eligible(State &state, const std::string &category) {
    std::vector<Product *> pool;
    std::map<std::string, Product>::iterator it = state.products.begin();
    while (it != state.products.end()) {
        Product &product = it->second;
        if (inCategory(product, category) && isVisible(product)) {
            pool.push_back(&product);
        }
        ++it;
    }
    return pool;
}

std::vector<Product *> search(State &state, const std::string &keyword) {
    std::string needle = lowerText(keyword);
    std::vector<Product *> pool;
    std::map<std::string, Product>::iterator it = state.products.begin();
    while (it != state.products.end()) {
        Product &product = it->second;
        if (isVisible(product) && lowerText(product.name).find(needle) != std::string::npos) {
            pool.push_back(&product);
        }
        ++it;
    }
    return pool;
}

std::vector<Product *> filterRange(State &state, const std::string &category,
                                   long long min_price, long long max_price, long long min_rating) {
    std::vector<Product *> pool;
    std::vector<Product *> candidates = eligible(state, category);
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        Product *product = candidates[i];
        long long best = bestPrice(*product);
        long long rating = effectiveRating(*product);
        if (best < min_price || best > max_price) {
            continue;
        }
        if (rating < min_rating) {
            continue;
        }
        pool.push_back(product);
    }
    return pool;
}

static bool compareOfferRows(const OfferRow &left, const OfferRow &right) {
    if (left.price != right.price) {
        return left.price < right.price;
    }
    return left.retailer < right.retailer;
}

std::vector<OfferRow> offerRows(const Product &product) {
    std::vector<OfferRow> rows;
    OfferRow base;
    base.retailer = "RET";
    base.price = product.price;
    rows.push_back(base);
    std::map<std::string, long long>::const_iterator it = product.offers.begin();
    while (it != product.offers.end()) {
        OfferRow row;
        row.retailer = it->first;
        row.price = it->second;
        rows.push_back(row);
        ++it;
    }
    std::sort(rows.begin(), rows.end(), compareOfferRows);
    return rows;
}

long long totalOffers(State &state, const std::string &category) {
    long long total = 0;
    std::vector<Product *> pool = eligible(state, category);
    for (std::size_t i = 0; i < pool.size(); ++i) {
        total += static_cast<long long>(offerCount(*pool[i]));
    }
    return total;
}
