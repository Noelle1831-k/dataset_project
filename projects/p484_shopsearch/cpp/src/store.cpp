#include "app.hpp"

State createStore() {
    State state;
    return state;
}

Product makeProduct(const std::string &id, const std::string &name, const std::string &category,
                    long long price, int rating, int stock) {
    Product product;
    product.id = id;
    product.name = name;
    product.category = category;
    product.price = price;
    product.rating = rating;
    product.stock = stock;
    product.reviews = 0;
    product.review_sum = 0;
    return product;
}

bool hasProduct(const State &state, const std::string &id) {
    return state.products.find(id) != state.products.end();
}

Product *getProduct(State &state, const std::string &id) {
    std::map<std::string, Product>::iterator it = state.products.find(id);
    if (it == state.products.end()) {
        return nullptr;
    }
    return &it->second;
}

void putProduct(State &state, const std::string &id, const Product &product) {
    state.products[id] = product;
}

bool dropProduct(State &state, const std::string &id) {
    return state.products.erase(id) > 0;
}

Product cloneProduct(const Product &product) {
    Product copy = product;
    copy.offers = product.offers;
    return copy;
}

long long bestPrice(const Product &product) {
    long long best = product.price;
    std::map<std::string, long long>::const_iterator it = product.offers.begin();
    while (it != product.offers.end()) {
        if (it->second < best) {
            best = it->second;
        }
        ++it;
    }
    return best;
}

long long worstPrice(const Product &product) {
    long long worst = product.price;
    std::map<std::string, long long>::const_iterator it = product.offers.begin();
    while (it != product.offers.end()) {
        if (it->second > worst) {
            worst = it->second;
        }
        ++it;
    }
    return worst;
}

std::size_t offerCount(const Product &product) {
    return product.offers.size();
}

long long reviewAvgBp(const Product &product) {
    if (product.reviews <= 0) {
        return 0;
    }
    return (static_cast<long long>(product.review_sum) * 10000LL) /
           (static_cast<long long>(product.reviews) * 5LL);
}

long long effectiveRating(const Product &product) {
    if (product.reviews <= 0) {
        return product.rating;
    }
    return (static_cast<long long>(product.rating) + reviewAvgBp(product)) / 2LL;
}
