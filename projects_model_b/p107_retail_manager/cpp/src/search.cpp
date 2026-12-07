#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::rowBefore(const SearchRow &left, const SearchRow &right, const string &sortKey,
                       const string &order) {
    if (sortKey == "sku") {
        if (left.sku == right.sku) return false;
        return order == "desc" ? left.sku > right.sku : left.sku < right.sku;
    }
    i64 a = 0;
    i64 b = 0;
    if (sortKey == "price") {
        a = left.price;
        b = right.price;
    } else if (sortKey == "stock") {
        a = left.stock;
        b = right.stock;
    } else if (sortKey == "sold") {
        a = left.sold;
        b = right.sold;
    }
    if (order == "desc") {
        a = -a;
        b = -b;
    }
    if (a != b) return a < b;
    return left.sku < right.sku;
}

SearchResult engine::scanCatalog(const vector<Product> &products, const map<string, i64> &soldBySku,
                                 i64 minPrice, i64 maxPrice, const string &sortKey,
                                 const string &order, i64 limit) {
    SearchResult result;
    for (const Product &product : products) {
        if (product.price < minPrice || product.price > maxPrice) continue;
        auto found = soldBySku.find(product.sku);
        i64 sold = found == soldBySku.end() ? 0 : found->second;
        result.rows.push_back(SearchRow{product.sku, product.price, product.qty, sold});
    }
    result.count = static_cast<i64>(result.rows.size());
    sort(result.rows.begin(), result.rows.end(), [&](const SearchRow &left, const SearchRow &right) {
        return rowBefore(left, right, sortKey, order);
    });
    if (result.count > limit) result.rows.resize(static_cast<size_t>(limit));
    return result;
}
